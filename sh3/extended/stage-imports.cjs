// Main code can call a fixed address in the currently resident stage.
// The address is a slot. Its implementation depends on the loaded file.
// Read symbol metadata only, independently of the caller's instructions.
const assert = require('node:assert/strict')

function entries(name) {
  const match = /^OVL_([0-9a-f]{8})$/.exec(name)
  assert(match, 'Use OVL_ followed by eight lowercase hex digits')
  const { stages } = require('./build.cjs')
  const id = match[1]
  const providers = []
  for (const [space, image] of stages) {
    const record = image.functions.get(id)
    if (record && !record.reason && record.addr === parseInt(id, 16)) providers.push(space)
  }
  assert(providers.length, 'Unknown stage entry ' + name)
  return { address: '0x' + id, providers: providers.sort() }
}

function resolve(image, name, kind, word) {
  const { main } = require('./build.cjs')
  assert(image === main, 'Stage imports are for the main executable')
  assert(kind === 4 && (word >>> 26 === 2 || word >>> 26 === 3), 'Expected a direct stage jump or call')
  assert.equal(word & 0x03ffffff, 0, 'A stage entry cannot have an addend')
  return entries(name).address
}

module.exports = { entries, resolve }
