// Only arithmetic helpers validated against the pinned PS2 image.
// Reproduce the behavioral checks with node --test sh3/extended/analysis/libgcc.test.cjs.
const integers=Object.freeze({
  __muldi3:'00122590',
  __divdi3:'00122608',
  __moddi3:'00122ca0',
  __udivdi3:'00123330',
  __umoddi3:'001238b0'
})
const doubles=Object.freeze({
  dpadd:'00124558',dpsub:'001245b0',dpmul:'00124618',dpdiv:'001248a0',
  dpcmp:'00124b00',dptoli:'00124c08',dptoul:'00124d30',litodp:'00124b50',
  dptofp:'00124cd8',fptodp:'00124120'
})
// Conversion from a signed 64-bit integer uses the software double ABI.
// GCC's single-precision sqrt expansion emits a direct libm fallback.
const helpers=Object.freeze({...integers,...doubles,__floatdidf:'00123e18',sqrtf:'0012bba0'})
module.exports={helpers,integers,doubles}
