// Ordered by increasing function size. Relative rates assume the same token mix.
const tiers = [
  { name: 'Terra', model: 'gpt-6.1-terra', maxBytes: 64, rate: 1 },
  { name: 'Sol',   model: 'gpt-6.2-sol',   maxBytes: 512, rate: 2 },
  { name: 'Astra', model: 'gpt-6.3-astra', maxBytes: Infinity, rate: 8 }
]

function route(bytes) {
  if (!Number.isSafeInteger(bytes) || bytes <= 0) throw Error('Invalid function size')
  return tiers.find(t => bytes <= t.maxBytes)
}

function workerTier(owner) {
  const prefix = owner.split(/[-_]/)[0].toLowerCase()
  const tier = tiers.find(t => t.name.toLowerCase() === prefix)
  if (!tier) throw Error('Use a model-prefixed worker name such as terra-01, sol-01 or astra-01')
  return tier
}

// Final-pass exceptions are explicit assignments, never a change to the
// size bands. A main address has the same identity in both work trees.
// Retain recorded assignments when a shift ends for historical rebuilds.
let roster
function assignedTier(owner, tier, key, run) {
  if (tier.name==='Sol'||!/^sol-[0-9]+$/.test(owner)||!key) return tier
  if (!run) {
    const path = require('node:path').join(__dirname,'runs','parallel-03','run.json')
    const fs = require('node:fs')
    if (!fs.existsSync(path)) return tier
    roster ??= JSON.parse(fs.readFileSync(path,'utf8'))
    run = roster
  }
  const id = key.replace(/^(?:main|split)-/,'')
  const sol = workerTier(owner)
  return run.owners?.[owner]===sol.model && run.solHandoffs?.[id]===owner ? sol : tier
}

function bySize(a, b) {
  return a.bytes - b.bytes || a.id.localeCompare(b.id)
}

function select(queue, owner, requested) {
  const tier = workerTier(owner)
  if (requested) {
    const actual = route(requested.ref.length)
    if (assignedTier(owner,actual,requested.id) !== tier) throw Error(requested.id+' is '+requested.ref.length+' bytes. Assign it to '+actual.name+'.')
    return [requested]
  }
  return queue.filter(j => j.tier === tier && j.state === 'ready')
}

function toCSV(queue) {
  const columns = ['address','name','bytes','instructions','tier','model','relative_token_rate','state','ranges','thunk']
  const lines = queue.map(j => ['0x'+j.id, j.name, j.bytes, j.bytes/4, j.tier.name,
    j.tier.model, j.tier.rate, j.state, j.ranges, j.thunk].join(','))
  return [columns.join(','), ...lines, ''].join('\n')
}

module.exports = { tiers, route, assignedTier, bySize, select, toCSV }
