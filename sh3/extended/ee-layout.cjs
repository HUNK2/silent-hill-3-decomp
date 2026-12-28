// High memory objects live beyond the main ELF load segment. Resolve only
// the boundaries described by the loader, startup routine and stage files.
const assert = require('node:assert/strict')
const { fromImage, hex } = require('./inventory.cjs')

function layout(image, stages) {
  assert.equal(image.space, 'main')
  const startup = fromImage(image, 0x100008, 100 * 4)
  const word = i => startup.readUInt32LE(4 * i)
  function address(high, low, reg) {
    assert.equal(word(high) >>> 16, 0x3c00 | reg, 'Expected LUI in the startup code')
    assert.equal(word(low) >>> 16, 0x2400 | reg << 5 | reg, 'Expected ADDIU with the same register')
    return (word(high) & 0xffff) * 65536 + (word(low) << 16 >> 16)
  }
  // Main thread setup takes stack start in a1 and size in a2.
  // Heap setup takes the start in a0 and the size in a1.
  assert.equal(word(91), 0x2403003c)
  assert.equal(word(92), 0x0000000c)
  assert.equal(word(98), 0x2403003d)
  assert.equal(word(99), 0x0000000c)
  const stack = address(81, 86, 5)
  const heap = address(94, 96, 4)
  assert.equal(heap, address(70, 72, 3))
  assert.equal(heap + address(95, 97, 5), stack)
  assert.equal(stack + address(82, 87, 6), 0x01ffff00)
  assert.equal(stages.size, 39)
  for (const stage of stages.values()) {
    assert.equal(stage.start, image.memEnd)
    assert(stage.start < stage.memEnd && stage.memEnd <= heap)
  }
  return { EE_STAGE_BASE: image.memEnd, EE_HEAP_BASE: heap, EE_STACK_BASE: stack }
}

// Section names were stripped. Recover the sizes from independent boundaries
// without using constants from the game's segment-size diagnostic routine.
function sizes(image, stages) {
  const boundary = layout(image, stages)
  const file = image.raw
  const read = at => fromImage(image, at, 4).readUInt32LE()
  const align = (x, n) => Math.ceil(x / n) * n
  const entry = file.readUInt32LE(24)
  const instruction = n => read(entry + n * 4)
  assert.equal(instruction(84) >>> 16, 0x3c08)
  assert.equal(instruction(89) >>> 16, 0x2508)
  const exit = (instruction(84) & 65535) * 65536 + (instruction(89) << 16 >> 16)
  assert.equal(read(exit), 0x24030023)
  assert.equal(read(exit + 4), 12)
  const text = align(exit + 8, 16)
  assert(image.functions.has(hex(text)))

  // The only long gap in the main survey begins with a DMA return packet
  // containing an MPG command. Its end is followed by the DMA channel table.
  const ranges = [...image.functions.values()].flatMap(f => f.spans).sort((a,b) => a[0] - b[0])
  const gaps = []
  for (let i = 1; i < ranges.length; i++) {
    const end = ranges[i - 1][1], next = ranges[i][0]
    if (next - end >= 4096) gaps.push([end, next])
  }
  assert.equal(gaps.length, 1)
  const vu = align(gaps[0][0], 128)
  assert.equal(read(vu) >>> 16, 0x6000)
  assert.equal(read(vu + 8), 0)
  assert.equal(read(vu + 12) >>> 24, 0x4a)
  const nextPacket = vu + ((read(vu) & 65535) + 1) * 16
  assert.equal(read(nextPacket) >>> 16, 0x6000)
  assert.equal(read(nextPacket + 12) >>> 24, 0x4a)
  // The first application routine looks up a channel number by hardware address.
  assert.equal(read(text + 12) >>> 16, 0x3c05)
  assert.equal(read(text + 16) >>> 16, 0x24a5)
  const data = (read(text + 12) & 65535) * 65536 + (read(text + 16) << 16 >> 16)
  assert(vu < data && data < gaps[0][1] && data % 128 === 0)
  for (let i = 0; i < 10; i++) {
    assert.equal(read(data + i * 8) >>> 16, 0x1000)
    assert.equal(read(data + i * 8 + 4), i)
  }
  // The final pair of addresses in ordinary data names the load base and end.
  // The math constants in the following aligned table are separate.
  const marker = Buffer.alloc(8)
  marker.writeUInt32LE(image.start)
  marker.writeUInt32LE(image.memEnd, 4)
  const tail = fromImage(image, data, image.dataEnd - data)
  const index = tail.indexOf(marker)
  assert(index >= 0 && index === tail.lastIndexOf(marker) && index % 8 === 0)
  const dataEnd = data + index + marker.length
  assert(fromImage(image, dataEnd, align(dataEnd, 128) - dataEnd).every(b => !b))

  const count = file.readUInt16LE(44)
  assert.equal(count, stages.size + 2)
  assert.equal(file.readUInt16LE(42), 32)
  const last = file.readUInt32LE(28) + (count - 1) * 32
  assert.equal(file.readUInt32LE(last), 1)
  assert.equal(file.readUInt32LE(last + 16), 0)
  const maxEnd = Math.max(...[...stages.values()].map(s => s.memEnd))
  assert.equal(file.readUInt32LE(last + 8), maxEnd)
  const stageEnd = maxEnd + file.readUInt32LE(last + 20)
  assert.equal(stageEnd - image.memEnd, align(maxEnd - image.memEnd, 2048))
  assert(stageEnd <= boundary.EE_HEAP_BASE)
  return { EE_TEXT_SIZE: vu - text, EE_VU_TEXT_SIZE: data - vu, EE_DATA_SIZE: dataEnd - data,
    EE_BSS_SIZE: image.memEnd - image.dataEnd, EE_STAGE_SIZE: stageEnd - image.memEnd }
}

function resolve(image, id, name, kind, word) {
  const { main, stages } = require('./build.cjs')
  assert(image === main && id !== '00100008', 'A separate main function must import the layout')
  const symbols = name.endsWith('_SIZE') ? sizes(main, stages) : layout(main, stages)
  assert(Object.hasOwn(symbols, name), 'Unknown EE boundary')
  const op = word >>> 26
  assert((kind === 5 && op === 15) || (kind === 6 && op === 9), 'Expected an EE address pair')
  assert.equal(word & 65535, 0, 'No addends on EE boundary symbols')
  return '0x' + hex(symbols[name])
}
module.exports = { layout, sizes, resolve }
