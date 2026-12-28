// The solver supplies C only. Isolated, pinned headers expose a small set of
// PS2 operations. No instruction list, address or bytes are taken from a target.
const fs=require('node:fs')
const path=require('node:path')
const assert=require('node:assert/strict')
const {sha}=require('./inventory.cjs')

const profiles=new Map([
  ['--ps2-vmetric',{kind:'vmetric',tool:'mwcc',name:'sh3_metric_squared3_volatile',file:'vu-metric-volatile-v1.h',
    digest:'ed3b25b657500956dfac77425b545d8576ec7909fcb549bd23e501d9c5538802'}],
  ['--ps2-vclipreset',{kind:'vclipreset',tool:'mwcc',name:'sh3_reset_clip_volatile',file:'vu-clip-reset-volatile-v1.h',
    digest:'723210c6c7222966f9954a151cff408c135bc43060e05a8d5748a15601820e85'}],
  ['--ps2-vbarrier',{kind:'vbarrier',tool:'mwcc',name:'sh3_barrier_enable_volatile',file:'ee-barrier-volatile-v1.h',
    digest:'6d605abf526f9b510fd263ac7eae3d2579e75e02afcda80ed62b8dfcacdcfa7e'}],
  ['--ps2-vfence',{kind:'vfence',tool:'mwcc',name:'sh3_load_fence_volatile',file:'ee-fence-volatile-v1.h',
    digest:'e737dc25aeb73174b6145912b784190e8bf5838ebc625bfb34079ace34b67f32'}],
  ['--ps2-vquantize',{kind:'vquantize',tool:'mwcc',name:'sh3_qvec_quantize4_volatile',file:'vu-quantize-volatile-v1.h',
    digest:'6079c48183f2e2a6271ed26f0958882521d3d364ee2ff26786102d082a6cb507'}],
  ['--ps2-vsquared',{kind:'vsquared',tool:'mwcc',name:'sh3_qvec_squared3_volatile',file:'vu-squared-volatile-v1.h',
    digest:'b9b45ba50f9c8ee956df07cd00654c96974a101e500a29e893706ebd4262c91c'}],
  ['--ps2-vdot',{kind:'vdot',tool:'mwcc',name:'sh3_dot4_volatile',file:'vu-dot-volatile-v1.h',
    digest:'acd4602a55ae729998852901a29f1c68577b6ecf70d9b1666e6a217c65101fc9'}],
  ['--ps2-sign',{kind:'sign',tool:'mwcc',name:'sh3_integer_sign',file:'ee-sign-v1.h',
    digest:'c8e71842af94899e00d80ac6f6e706753e1a4059851f468575ad821f9d12a267'}],
  ['--ps2-translate',{kind:'translate',tool:'mwcc',name:'sh3_translate_matrix4',file:'vu-translate-v1.h',
    digest:'c5616c64332f6c220c24a13bd389fe7ea34a81158a3b9b8ef518042e8be5253d'}],
  ['--ps2-packet',{kind:'packet',tool:'mwcc',name:'sh3_packet_copy',file:'ee-packet-v1.h',
    digest:'b7aff0e4cc9b632cc902011f5f618f8b08fc7e228830153f4f1068ebf1a049e0'}],
  ['--ps2-direction',{kind:'direction',tool:'mwcc',name:'sh3_direction3',file:'vu-direction-v1.h',
    digest:'801f0d8d809a5c78cfec4356504f2583e71622d42a797a4df5a9e479b6976880'}],
  ['--ps2-gwide',{kind:'gwide',tool:'ee-gcc',alternate:'ee-296',name:'sh3_unsigned_product',file:'ee-gnu-product-v1.h',
    digest:'274f0add0932374b8b7194b24c219e8f7202b8d2af181e3bd320ed9be7d1997c'}],
  ['--ps2-gate',{kind:'gate',tool:'mwcc',name:'sh3_gate_',file:'ee-gate-v1.h',
    digest:'8eb7bc535d97b8c80e178ebb5721be5d00366b4897a3a14344544f6223899f2d'}],
  ['--ps2-screen',{kind:'screen',tool:'mwcc',name:'sh3_screen_',file:'vu-screen-v1.h',
    digest:'4b42cef94a9a12604807c5136b40c45b91d2ef92faff8f2631549580aab604ef'}],
  ['--ps2-gmult',{kind:'gmult',tool:'ee-gcc',alternate:'ee-296',name:'sh3_gmult_low',file:'ee-gnu-mult-low-v1.h',
    digest:'58c22997d50fc854d919fb437c7c1b49a5a409f0c2cb7bb1e6e5d2fb01ac963e'}],
  ['--ps2-wordfloat',{kind:'wordfloat',tool:'mwcc',name:'sh3_word_float',file:'ee-word-float-v1.h',
    digest:'323274d786600c18d02fe90ab463920bd4ec3e6850a695cee9b5f1002813ceff'}],
  ['--ps2-linkpc',{kind:'linkpc',tool:'mwcc',name:'sh3_link_pc',file:'ee-link-pc-v1.h',
    digest:'30cca8e6f84d14a3cf42a24aea4479e1b2919c3adc3163e29cdd854a1491a6aa'}],
  ['--ps2-xzmetric',{kind:'xzmetric',tool:'mwcc',name:'sh3_metric_squared_xz',file:'vu-metric-xz-v1.h',
    digest:'4fd897fc0f82328982ed3f99e4bb2ffd224668423d022b69902ea98e40fa5e8b'}],
  ['--ps2-select',{kind:'select',tool:'mwcc',name:'sh3_select_zero',file:'ee-select-zero-v1.h',
    digest:'2243cd39d7a58459ebeddaea0faf813632e9ce670b76c2c4df6e621751ce2659'}],
  ['--ps2-interleave',{kind:'interleave',tool:'mwcc',name:'sh3_interleave16',file:'ee-half-interleave-v1.h',
    digest:'7feef6a455b937840e6de364afde971b70e53542b83f252360defb24552d61bf'}],
  ['--ps2-gthread',{kind:'gthread',tool:'ee-gcc',alternate:'ee-296',name:'sh3_gthread_current',file:'ee-gnu-thread-v1.h',
    digest:'a76e572243f44086cbdb3530390c8e4f5f83ec8320e22f980dc7bb1afaca12d1'}],
  ['--ps2-gfill',{kind:'gfill',tool:'ee-gcc',alternate:'ee-296',name:'sh3_gfill_',file:'ee-gnu-fill-v1.h',
    digest:'8c5ddfa4062b3f92c394a656e24c08bb434f0a4e3229691298adf102cf7720c7'}],
  ['--ps2-gselect',{kind:'gselect',tool:'ee-gcc',alternate:'ee-296',name:'sh3_clear_if',file:'ee-gnu-select-v1.h',
    digest:'39b0fedfb84089bcfaa059bf0bbdd6104fdef5b1d976fa01e8883c7ad7eb4be8'}],
  ['--ps2-sqrtnorm',{kind:'sqrtnorm',tool:'mwcc',name:'sh3_sqrt_normalize',file:'vu-sqrt-normalize-v1.h',
    digest:'6e75a4c907d9a8109f83c149c7f45afb68ae5e7ddbe5f351368332e2ed7b4e34'}],
  ['--ps2-iabs',{kind:'iabs',tool:'mwcc',name:'sh3_iabs',file:'ee-iabs-v1.h',
    digest:'98349261246f585483e09fb784ee457846593e799d3bb75db3d67e7d28a4851f'}],
  ['--ps2-gzero',{kind:'gzero',tool:'ee-gcc',alternate:'ee-296',name:'sh3_zero_block_at',file:'ee-gnu-zero-v1.h',
    digest:'df39b0e91a6c8bfb9018079882e1c539004f9ef52a523c4b7d64baa535b68702'}],
  ['--ps2-weighted',{kind:'weighted',tool:'mwcc',name:'sh3_weighted_pair4',file:'vu-weighted-pair-v1.h',
    digest:'45c56e5ddc73892274f10a51262a48a9609160fd2e3c7c802194a625f968e1ec'}],
  ['--ps2-point',{kind:'point',tool:'mwcc',name:'sh3_transform_point3',file:'vu-point-v1.h',
    digest:'b95e8049ee1e66685ba882fa92f899cef1e0736a40c28eb7a0020886451f6280'}],
  ['--ps2-rottranspose',{kind:'rottranspose',tool:'mwcc',name:'sh3_rot_transpose',file:'ee-rot-transpose-v1.h',
    digest:'ee7e504fd754044d97c11d01975d9fed64b467e3815c41b6b4e3b3ba9164f786'}],
  ['--ps2-gfifo',{kind:'gfifo',tool:'ee-gcc',alternate:'ee-296',name:'sh3_fifo_write',file:'ee-gnu-fifo-v1.h',
    digest:'980a20ae764a4a53141df42bae89f626d2543a884bbeac637bb2f8687ce26673'}],
  ['--ps2-planar',{kind:'planar',tool:'mwcc',name:'sh3_planar_distance_xy',file:'ee-planar-v1.h',
    digest:'5eea99df3b9824270c0d7675f7890e24ecf031bb879dd524a54d1357835bf0e9'}],
  ['--ps2-gmmi',{kind:'gmmi',tool:'ee-gcc',alternate:'ee-296',name:'sh3_mmi_',file:'ee-gnu-mmi-v1.h',
    digest:'e292f3a62634222129f7d15561d493c9d898cb4ceff0405f1a8896b5bc5429ae'}],
  ['--ps2-gvureset',{kind:'gvureset',tool:'ee-gcc',alternate:'ee-296',name:'sh3_gvu_reset',file:'vu-gnu-reset-v1.h',
    digest:'efc241787e2450bfbf6b032658cce228e40ede5fac6f77d63e6d81e614c2c3cb'}],
  ['--ps2-fpr',{kind:'fpr',tool:'mwcc',name:'sh3_fpr_',file:'ee-fpr-v1.h',
    digest:'30f3be3af0d7a2afef39b093a9f459ed472c2ded34b73b89e7d1fa9772c41956'}],
  ['--ps2-xyzscale',{kind:'xyzscale',tool:'mwcc',name:'sh3_xyzscale_',file:'vu-xyz-scale-v1.h',
    digest:'206ebe2e942e99b3e24b1c2a2d517dc603176340eb66648098da37b031ba7b41'}],
  ['--ps2-product',{kind:'product',tool:'mwcc',name:'sh3_product',file:'ee-product-v1.h',
    digest:'b169ab5af1dd8980bb3765c6696002129f9c1171d6cfd440ef858dfc37205192'}],
  ['--ps2-gblock',{kind:'gblock',tool:'ee-gcc',alternate:'ee-296',name:'sh3_block_copy',file:'ee-gnu-block-v1.h',
    digest:'66f90a016edfe53c182e56398ea931aa1e90da9bbf6cec956491d200781d9f01'}],
  ['--ps2-veccopy',{kind:'veccopy',tool:'mwcc',name:'sh3_vector_copy',file:'vu-copy-v1.h',
    digest:'b3e55cdd9113db697ac7bf08ef73bd28380ccd4a5b0bcdf705c1d599d0bd9c61'}],
  ['--ps2-qvec',{kind:'qvec',tool:'mwcc',name:'sh3_qvec_',file:'vu-quantized-v1.h',
    digest:'4463f7120adcec684b41d441d162541891f1a4e1f8841aed58d4055b60fda06d'}],
  ['--ps2-quat',{kind:'quat',tool:'mwcc',name:'sh3_quat_rotation',file:'vu-quaternion-v1.h',
    digest:'7bf93365b8eb30607d57cf4fdbc49180e70e1de780acbf5cbcb34f53ddb64cef'}],
  ['--ps2-prefetch',{kind:'prefetch',tool:'mwcc',name:'sh3_prefetch_read',file:'ee-prefetch-v1.h',
    digest:'58f6bf5c1e851e81bf152f1959afe054a824a2c36c291938b8699488301e0cf7'}],
  ['--ps2-packpair',{kind:'packpair',tool:'mwcc',name:'sh3_pack_',file:'ee-pack-pair-v1.h',
    digest:'ef23334bce9d97af86465c79175d7e47e21d5bdfdc8eea16072d99e38aa21389'}],
  ['--ps2-bytesub',{kind:'bytesub',tool:'mwcc',name:'sh3_subtract_bytes',file:'ee-subtract-bytes-v1.h',
    digest:'435413f0b8a4c93c490d610ef5d7c60a45a44b78d74d8e5e0e1b96e32dc57d5c'}],
  ['--ps2-byteblend',{kind:'byteblend',tool:'mwcc',name:'sh3_blend_bytes',file:'ee-blend-bytes-v1.h',
    digest:'ce99ca95fb0d40bc494fcd49d071fa7327bc6ebbd646ac9800d6b2556915b5ba'}],
  ['--ps2-gproject',{kind:'gproject',tool:'ee-296',name:'sh3_gproject_',file:'vu-gnu-projection-v1.h',
    digest:'213134b1825aa4dd2881820f85480595696578b4354b24ad9956b79e8086829c'}],
  ['--ps2-clipreset',{kind:'clipreset',tool:'mwcc',name:'sh3_reset_clip',file:'vu-clip-reset-v1.h',
    digest:'131c7d3cd8acb0a4f8e4aafa72361dfe399a4adb64afcb3896f545748b4701db'}],
  ['--ps2-floatword',{kind:'floatword',tool:'mwcc',name:'sh3_float_word',file:'ee-floatword-v1.h',
    digest:'9e4b7cd0df0c5513d218202d77ac1766b9e4071b9875528ce7dec99456f99425'}],
  ['--ps2-fixed4',{kind:'fixed4',tool:'mwcc',name:'sh3_fixed4_',file:'vu-fixed4-v1.h',
    digest:'db7c8e71c80c189cb479c52269d06daeb95580abbb864ed0c2f85725700c834c'}],
  ['--ps2-scale',{kind:'scale',tool:'mwcc',name:'sh3_scale_',file:'vu-scale-v1.h',
    digest:'85e028c1e6b3486d8e04f566fbac32897d4ca754e10f9958cf32a1dc16b6224e'}],
  ['--ps2-projection',{kind:'projection',tool:'mwcc',name:'sh3_project_vertex',file:'vu-projection-v1.h',
    digest:'aad87b5db7531ad6c6b77288509ebdc726a0ad3a74d5c48bd662fc0e3ec244e1'}],
  ['--ps2-minword',{kind:'minword',tool:'mwcc',name:'sh3_minword',file:'ee-minword-v1.h',
    digest:'ed190b740735594029e99864a2054e9f0f7d311a97b84f49fb2e594e89e265e4'}],
  ['--ps2-gmatrix',{kind:'gmatrix',tool:'ee-296',name:'sh3_gmatrix_',file:'vu-gnu-matrix-v1.h',
    digest:'950f2e7acad5aab5e824c8ec396cc64536ac2be169156e81f8b661d216c8aa56'}],
  ['--ps2-packed',{kind:'packed',tool:'mwcc',name:'sh3_packed_',file:'ee-packed-v1.h',
    digest:'d08223c4675829afa1340b1f2bff24515471fef3e9f8b518aab33d144ae7727e'}],
  ['--ps2-fixed',{kind:'fixed',tool:'mwcc',name:'sh3_fixed_xyz',file:'vu-fixed-v1.h',
    digest:'ccb585ae95f6f1a8c3224247f8f077f1b023e2d53f16e0c5a42774fafe774f92'}],
  ['--ps2-gvec',{kind:'gvec',tool:'ee-296',name:'sh3_gvec_',file:'vu-gnu-v1.h',
    digest:'20a4f199ec04f83653d99dd671e53f495dc3e1c839199048cb954e19dfd91905'}],
  ['--ps2-basis',{kind:'basis',tool:'mwcc',name:'sh3_copy_basis',file:'ee-basis-v1.h',
    digest:'3cd36626dc471c7cd2ba2e219e9bf1ef954a2fbce312645c0352f9ef8dc9c046'}],
  ['--ps2-matrixmix',{kind:'matrixmix',tool:'mwcc',name:'sh3_matrix_mix',file:'vu-matrix-mix-v1.h',
    digest:'97a1f96b4ac565feb66757f05a3d102cd466439bff0731ba4f6941415301b1b9'}],
  ['--ps2-aligned',{kind:'aligned',tool:'ee-296',name:'sh3_aligned_',file:'ee-aligned-v1.h',
    digest:'7a0ea009e1a9c6624afb5f718a8f14ceb03c559896c8e5b9f626724e0714dc53'}],
  ['--ps2-divide',{kind:'divide',tool:'ee-296',name:'sh3_divide',file:'vu-divide-v1.h',
    digest:'9da874f29405ee0ed042227f9ee75b7f592e809261267b0e5f84a6e7ca924b6e'}],
  ['--ps2-fence',{kind:'fence',tool:'mwcc',name:'sh3_load_fence',file:'ee-fence-v1.h',
    digest:'ad3847a8d4e176ec60c5648c604916f228a5742004edd27cfcad54bc7f05dcd5'}],
  ['--ps2-integer',{kind:'integer',tool:'mwcc',name:'sh3_int_',file:'ee-integer-v1.h',
    digest:'ac80565068276f8f3c6ab3bbf182787ed4cf4fdf6984d1527bbab2aaebc86c7e'}],
  ['--ps2-transform',{kind:'transform',tool:'mwcc',name:'sh3_transform_vector',file:'vu-transform-v1.h',
    digest:'1bed9f5e90235bf5d7866803c4378f884e9d247b26cb0acde82a9af1c2b4432d'}],
  ['--ps2-cache',{kind:'cache',tool:'ee-296',alternate:'ee-gcc',name:'sh3_cache_',file:'ee-cache-v1.h',
    digest:'c2c65e6425e68a54c1fba37279608038d6136ea48a477f7685984cc3bd90b7a2'}],
  ['--ps2-dot',{kind:'dot',tool:'mwcc',name:'sh3_dot',file:'vu-dot-v1.h',
    digest:'75f593fea5f43d75a478af7005ccb1ab47d79a7844db5f23be9b3ec350d98179'}],
  ['--ps2-position',{kind:'position',tool:'mwcc',name:'sh3_position_',file:'ee-position-v1.h',
    digest:'c83446e3fdf31d40746c894adc8f2b5a40efdc8b8ae4c493c42376da9f5c1059'}],
  ['--ps2-relative',{kind:'relative',tool:'mwcc',name:'sh3_relative3',file:'vu-relative-v1.h',
    digest:'be3d7fac46f1828fd74460b5432f1525aae36a4532ca97342bcd15ea07889d98'}],
  ['--ps2-barrier',{kind:'barrier',tool:'mwcc',name:'sh3_barrier_enable',file:'ee-barrier-v1.h',
    digest:'4b4bc7212be23120f549664bdb3d7f613fb6e020283d475d0378219fbed12f10'}],
  ['--ps2-status',{kind:'status',tool:'ee-296',alternate:'ee-gcc',name:'sh3_status_',file:'ee-status-v1.h',
    digest:'647c85ed0bd577077f311eacbd157132098fe68d592bae4d32787a6c6cb49189'}],
  ['--ps2-magnitude',{kind:'magnitude',tool:'mwcc',name:'sh3_magnitude_',file:'ee-magnitude-v1.h',
    digest:'4eefdc2fa81cb383ef92183c86dc18b7e2d55d5956d1084267df3904e57fa270'}],
  ['--ps2-displacement',{kind:'displacement',tool:'mwcc',name:'sh3_displacement3',file:'vu-displacement-v1.h',
    digest:'331d78bd134b2c4065dea72c694682610d3382229ae8bb30dfff4f4a733a37d5'}],
  ['--ps2-blend4',{kind:'blend4',tool:'mwcc',name:'sh3_interpolate4',file:'vu-blend4-v1.h',
    digest:'ec6ea8790d2d47c2f5481742184479e4afa4e4d2bd48285732f7ecedc4f4e5ca'}],
  ['--ps2-sync',{kind:'sync',tool:'ee-296',alternate:'ee-gcc',name:'sh3_ee_sync_',file:'ee-sync-v1.h',
    digest:'0f704ddef4e49ee9b3a930daed43ec2c7b3c94fc271057a153e5c0883bd6f53e'}],
  ['--ps2-xyz',{kind:'xyz',tool:'mwcc',name:'sh3_xyz_',file:'vu-xyz-v1.h',
    digest:'699acaf16fe2943aed26637c4752bf7f6a07978a5c0299e954989b1622aceb45'}],
  ['--ps2-offset',{kind:'offset',tool:'mwcc',name:'sh3_offset4',file:'vu-offset-v1.h',
    digest:'72bcec28e04c251db24468cb6f9c974c6731c2efe21b99ad606ab72c1c6641c3'}],
  ['--ps2-length',{kind:'length',tool:'mwcc',name:'sh3_length_',file:'ee-length-v1.h',
    digest:'558f780bbf5b8c3a03b50c2765edfc30a389ed605866faf2be5467371193e255'}],
  ['--ps2-cross',{kind:'cross',tool:'mwcc',name:'sh3_cross3',file:'vu-cross-v1.h',
    digest:'46be975577487a17bd18b5c1bcbe7ceef288b33fec2c6ebd494da15efc057c2f'}],
  ['--ps2-transpose',{kind:'transpose',tool:'mwcc',name:'sh3_transpose',file:'ee-transpose-v1.h',
    digest:'f50b5b1c0125d4ab2d9c8b6e3a74e7b8a6dc0ed87d168b60d27bf5308f045798'}],
  ['--ps2-rigid',{kind:'rigid',tool:'mwcc',name:'sh3_rigid_inverse',file:'ee-rigid-v1.h',
    digest:'a334a538a3818a9726a7119d82819bb976c266c11ccc14b4f4c2a119d144a4d3'}],
  ['--ps2-metric',{kind:'metric',tool:'mwcc',name:'sh3_metric_',file:'vu-metric-v1.h',
    digest:'35dc5be86bdfa69b2970da8c99a2b6fb5e1e322b6caf301946ebe9f457355fa0'}],
  ['--ps2-lerp',{kind:'lerp',tool:'mwcc',name:'sh3_lerp3',file:'vu-lerp-v1.h',
    digest:'352b3070e6dc43ac249973c55210ed45d46e930decf945ff4555c96856ec3d34'}],
  ['--ps2-spatial',{kind:'spatial',tool:'mwcc',name:'sh3_spatial_',file:'ee-spatial-v1.h',
    digest:'30ccad7639603db815b3e759a44b56c0c376e4e63ee5224c48f6f1cdc4599e12'}],
  ['--ps2-components',{kind:'components',tool:'mwcc',name:'sh3_vec_',file:'vu-components-v1.h',
    digest:'6fcac075e3228c4ec74a97732b0631b9ce777f57ba8bbd92abd0666565213390'}],
  ['--ps2-store',{kind:'store',tool:'mwcc',name:'sh3_store_',file:'ee-store-v1.h',
    digest:'d8cd1cb529f61e6f30422d8f575c31019fbcf2410c8431476f322db93cb006b5'}],
  ['--ps2-transfer',{kind:'transfer',tool:'mwcc',name:'sh3_transfer_',file:'ee-transfer-v1.h',
    digest:'1dbd56a1af6111062536c405f3fe8368ab08b3e73cc5f0f0c0680177e10ac4ea'}],
  ['--ps2-blend',{kind:'blend',tool:'mwcc',name:'sh3_blend3',file:'vu-blend-v1.h',
    digest:'ebf75ce0acd1153a62676664e784057d131b09ef1baf7096359c5d7074750032'}],
  ['--ps2-unary',{kind:'unary',tool:'mwcc',name:'sh3_unary_',file:'ee-unary-v1.h',
    digest:'f3c9f73ecfa7fedd8427696bc332a2e441b3141fa5decba36d1cdb126f099585'}],
  ['--ps2-zero',{kind:'zero',tool:'mwcc',name:'sh3_zero_quad',file:'ee-zero-v1.h',
    digest:'16cac6767d7e35912c16fbdd4c05806086ee9cf3ac6a7e1334a660a11f20a512'}],
  ['--ps2-fpu',{kind:'fpu',tool:'mwcc',name:'sh3_fpu_',file:'ee-fpu-v1.h',
    digest:'5589563458e3bc43b5e3d565b8d6b1bf5fb9247c5b07bdb8eb1726ec101fb180'}],
  ['--ps2-geometry',{kind:'geometry',tool:'mwcc',name:'sh3_geo_',file:'vu-geometry-v1.h',
    digest:'4ff64602ad1322efcee526743fda06de9b19e49cb42caa1a161d903793b5377f'}],
  ['--ps2-vu',{kind:'vu',tool:'mwcc',name:'sh3_vu_',file:'vu-vector-v1.h',
    digest:'3b52f16c44a8f559023fe7e9ec4b70237297f07b17f0afcbb1e6b6c087a589ad'}],
  ['--ps2-distance',{kind:'distance',tool:'mwcc',name:'sh3_distance3',file:'ee-distance-v1.h',
    digest:'fe1f67a76a11b09fb5bc29891e43981f21d2545c8d960411e96bd7374f0c58a4'}],
  ['--ps2-matrix',{kind:'matrix',tool:'mwcc',name:'sh3_copy_matrix4',file:'ee-matrix-v1.h',
    digest:'8aa78080c2b47213654f30677b427eb92bd4ecd4b7eb9ec059a595fee98a0409'}],
  ['--ps2-syscall',{kind:'syscall',tool:'ee-296',name:'sh3_ee_syscall',file:'ee-syscall-v1.h',
    digest:'cef1672510d4f2d669bf28c10c3f940d991a43be094d746f5e63d2489beb7591'}],
  ['--ps2-pair',{kind:'pair',tool:'mwcc',name:'sh3_copy_pair',file:'ee-pair-v1.h',
    digest:'b5c0e0e342a71b4535a97fd080ed00b70db93b5d6f76d04d9a44e85ab1dd3c38'}],
  ['--ps2-quad',{kind:'quad',tool:'mwcc',name:'sh3_copy_quad',file:'ee-quad-v1.h',
    digest:'0e4797a65e30ecedaf9e343d6e9d980e2dc1f5875f48a80582131ce785896968'}]
])
function header(h){
  const buf=fs.readFileSync(path.join(__dirname,'hardware',h.file))
  assert.equal(sha(buf),h.digest,'Unexpected PS2 helper source '+h.file)
  return buf
}
function recoveryFiles(){
  return [...profiles.values()].map(h=>({file:h.file,digest:h.digest,data:header(h)}))
}
function selection(j,options,tool,expected=[]){
  const selected=options.filter(s=>profiles.has(s)).sort().map(s=>profiles.get(s))
  const normal=options.filter(s=>!profiles.has(s))
  assert.equal(new Set(selected).size,selected.length,'Repeated PS2 helper option')
  for(const profile of selected){
    assert(tool===profile.tool||(profile.alternate&&tool===profile.alternate),'Wrong compiler for PS2 helper')
    const companion=expected.some(p=>p.context&&p.hardware?.kind.split('-').includes(profile.kind))
    if(profile.kind==='syscall'){
      assert.deepEqual(normal,['--ee-296'],'Use the standard GNU 2.96 profile for kernel traps')
      assert(j.bytes===16&&j.span===16&&j.lo===j.addr&&!j.unitOnly&&
        j.ops.some(op=>/^syscall\b/.test(op)),'Expected a complete EE kernel wrapper')
    }else if(profile.kind==='cache'){
      assert(!j.unitOnly&&j.lo===j.addr&&j.span===j.bytes,'Use a contiguous EE cache routine')
      assert(j.ops.some(op=>/^_?cache (DXLTG|DXWBIN|DXIN|DHWBIN),/.test(op))&&
        j.ops.some(op=>/^_?sync 0x0$/.test(op)),'Missing EE data-cache operation')
    }else if(profile.kind==='status'){
      assert(!j.unitOnly&&j.lo===j.addr&&j.span===j.bytes,'Use a contiguous EE status routine')
      assert(j.ops.some(op=>/^_?(?:mfc0 \w+,Status|[ed]i)$/.test(op)),'Missing EE status operation')
    }else if(profile.kind==='sync'){
      assert(!j.unitOnly&&j.lo===j.addr&&j.span===j.bytes,'Use a contiguous EE routine for synchronization')
      assert(j.ops.some(op=>/^_?sync 0x0$/.test(op)),'Missing EE sync.l')
    }else if(!companion){
      const required=operations.get(profile.kind)
      if(required){
        for(const instruction of required)
          assert(j.ops.some(op=>op.replace(/^_/,'').startsWith(instruction+' ')),'Missing '+profile.kind+' operation '+instruction)
      }else if(sequences.has(profile.kind)){
        assert(sequences.get(profile.kind)(serial(j.ops),j.lo),'Missing '+profile.kind+' sequence')
      }else if(profile.kind==='gate'){
        assert(j.ops.some(s=>/^_?mov[zn] \w+,zero,\w+$/.test(s)),'Missing conditional word clear')
      }else if(profile.kind==='linkpc'){
        assert(j.ops.some(s=>/^_?addiu (?:[avst]\d+|gp|fp),ra,(?:0x)?0$/.test(s)),'Missing EE link register read')
      }else if(profile.kind==='prefetch'){
        assert(j.ops.some(s=>/^_?pref 0x0,/.test(s)),'Missing data read prefetch')
      }else if(profile.kind==='packpair'){
        assert(j.ops.some(op=>/^_?pextl[hw] /.test(op)),'Missing low integer interleave')
      }else if(profile.kind==='clipreset'){
        assert(j.ops.some(op=>/^_?ctc2 zero,vc2$/.test(op)),'Missing VU0 clip reset')
      }else if(profile.kind==='position'){
        const ops=j.ops.map(op=>op.replace(/^_/,''))
        assert(ops.some(op=>op.startsWith('lq t7,'))&&
          (ops.includes('pcpyud t7,t7,zero')||ops.filter(op=>op.startsWith('sq t7,')).length>=3),
          'Missing position transfer')
      }else if(profile.kind==='packed'){
        assert(j.ops.some(op=>/^_?(pmaxw|pnor|pand|por) /.test(op)),'Missing packed integer operation')
      }else if(profile.kind==='fixed'){
        for(const instruction of [/^_?lqc2 /,/^_?vftoi(4|12)\.xyz /,/^_?sqc2 /])
          assert(j.ops.some(op=>instruction.test(op)),'Missing fixed-point XYZ operation')
      }else if(profile.kind==='gthread'){
        assert(j.bytes>16&&j.span===j.bytes&&j.lo===j.addr&&!j.unitOnly,
          'Use the interrupt thread query within an ordinary contiguous routine')
        const traps=j.ops.filter(s=>/^_?syscall\b/.test(s))
        assert(traps.length===1&&j.ops.some((s,i)=>s==='li v1,-0x2f'&&j.ops[i+1]==='syscall 0x0'),
          'Expected one interrupt thread query')
      }else if(profile.kind==='gselect'){
        assert(j.ops.some(s=>/^_?movn \w+,zero,\w+$/.test(s)),'Missing conditional clear')
      }else if(profile.kind==='iabs'){
        const ops=j.ops.map(s=>s.replace(/^_/,''))
        assert(ops.some((op,i)=>{
          const value=/^slt t7,(\w+),zero$/.exec(op)?.[1]
          return value&&ops[i+1]==='sub t6,zero,'+value&&ops.slice(i+2,i+4).some(s=>/^movn \w+,t6,t7$/.test(s))
        }),'Missing signed magnitude operation')
      }else if(profile.kind==='rottranspose'){
        for(const [op,count] of [['lq',4],['sq',4],['lw',6],['sw',6]])
          assert(j.ops.filter(s=>new RegExp('^_?'+op+' t[0-3],').test(s)).length>=count,
            'Missing basis transpose '+op)
      }else if(profile.kind==='basis'){
        for(const op of ['lq','sq'])for(const [reg,n] of [['t7',2],['t6',1]])
          assert(j.ops.filter(s=>s.replace(/^_/,'').startsWith(op+' '+reg+',')).length>=n,'Missing basis transfer')
      }else if(profile.kind==='matrixmix'){
        const ops=j.ops.map(s=>s.replace(/^_/,''))
        for(const [op,count] of [['vsubx.w',1],['lqc2',8],['vmulax.xyzw',4],['vmaddw.xyzw',4],['sqc2',4]])
          assert(ops.filter(s=>s.startsWith(op+' ')).length>=count,'Missing matrix interpolation '+op)
      }else if(profile.kind==='fence'){
        assert(j.ops.some(op=>/^_?sync 0x0$/.test(op)),'Missing MWCC load fence')
      }else if(profile.kind==='barrier'){
        assert(j.ops.some(op=>/^_?sync 0x0$/.test(op))&&j.ops.some(op=>/^_?ei$/.test(op)),'Missing synchronized interrupt enable')
      }else if(profile.kind==='xyz'){
        assert(j.ops.some(op=>/^_?v(add|sub)\.xyz /.test(op)),'Missing XYZ operation')
      }else if(profile.kind==='spatial'){
        const has=pattern=>j.ops.some(op=>pattern.test(op))
        const normalize=has(/^_?vrsqrt /)&&has(/^_?vmulq\.xyz /)
        const mix=has(/^_?vsubx\.w /)&&has(/^_?vmaddw\.xyz /)
        const distance=has(/^_?madda\.S f9,f9$/i)&&has(/^_?sqrt\.S /i)
        assert(normalize||mix||distance,'Missing spatial vector operation')
      }else if(['vu','geometry','components'].includes(profile.kind)){
        assert(j.ops.some(s=>/^_?(?:lqc2|sqc2|v[a-z])/.test(s)),'Missing vector unit operation')
      }else if(['magnitude','unary'].includes(profile.kind)){
        assert(j.ops.some(s=>/^_?(?:abs|sqrt)\.S /i.test(s)),'Missing single precision unary operation')
      }else if(['blend','lerp'].includes(profile.kind)){
        assert(j.ops.some(s=>/^_?vsubx\.w /.test(s))&&j.ops.some(s=>/^_?vmaddw\.xyz /.test(s)),'Missing vector interpolation')
      }else if(profile.kind==='zero'){
        assert(j.ops.some(s=>/^_?sq zero,/.test(s)),'Missing aligned quadword zero store')
      }else if(profile.kind==='fpu'){
        assert(j.ops.some(s=>/^_?(?:madda?\.S|cvt\.w\.S|max\.S|min\.S)\s/i.test(s)),
          'No corresponding floating-point operation')
      }else if(profile.kind==='distance'){
        assert(j.ops.some(s=>/^_?madda\.S f9,f9$/i.test(s))&&j.ops.some(s=>/^_?sqrt\.S /i.test(s)),
          'Missing three-component length calculation')
      }else if(['quad','transfer','pair','matrix','store'].includes(profile.kind)){
        const regs=['quad','transfer'].includes(profile.kind)?['t7']:['t6','t7']
        for(const reg of regs)for(const op of ['lq','sq'])
          assert(j.ops.filter(s=>s.replace(/^_/,'').startsWith(op+' '+reg+',')).length>=(profile.kind==='matrix'?2:1),
            'Missing '+op+' '+reg+' in target or verified context')
      }
    }
  }
  return {normal,selected}
}
// Newer helpers need their whole instruction sequence, in order and with
// consistent registers, not only the separate mnemonics. The last one may
// fill the delay slot of the return, so that pair is put back in order.
const serial=all=>{
  const ops=all.map(op=>op.replace(/^_/,''))
  for(let i=0;i+1<ops.length;i++)if(ops[i]==='jr ra'){[ops[i],ops[i+1]]=[ops[i+1],ops[i]];i++}
  return ops
}
const run=(ops,patterns)=>ops.some((_,i)=>patterns.every((p,k)=>p.test(ops[i+k]||'')))
const sequences=new Map([
  ['vmetric',ops=>run(ops,[/^lqc2 vf1,0x0\(/,/^lqc2 vf2,0x0\(/,/^vsub\.xyz vf3,vf1,vf2$/,/^vmul\.xyz vf3,vf3,vf3$/,
    /^vaddz\.x vf3,vf3,vf3$/,/^vaddy\.x vf3,vf3,vf3$/,/^qmfc2 t0,vf3$/,/^mtc1 t0,f12$/,/^sw t0,0x0\(/])],
  ['vclipreset',ops=>ops.includes('ctc2 zero,vc2')],
  ['vfence',ops=>ops.includes('sync 0x0')],
  ['vbarrier',ops=>run(ops,[/^sync 0x0$/,/^ei$/])],
  ['vquantize',ops=>ops.some((s,i)=>{
    const at=/^lqc2 vf4,(0x0\(\w+\))$/.exec(s)?.[1]
    return at&&ops[i+1]==='vftoi4.xyzw vf5,vf4'&&ops[i+2]==='vitof4.xyzw vf4,vf5'&&ops[i+3]==='sqc2 vf4,'+at
  })],
  ['vsquared',ops=>run(ops,[/^lqc2 vf4,0x0\(/,/^vmove\.xyzw vf5,vf4$/,/^vmul\.xyz vf5,vf4,vf5$/,
    /^vaddy\.x vf5,vf5,vf5$/,/^vaddz\.x vf5,vf5,vf5$/,/^qmfc2 v0,vf5$/,/^mtc1 v0,f\d+$/])],
  ['vdot',ops=>run(ops,[/^lqc2 vf4,0x0\(/,/^lqc2 vf5,0x0\(/,/^vmul\.xyzw vf5,vf4,vf5$/,/^vaddy\.x vf5,vf5,vf5$/,
    /^vaddz\.x vf5,vf5,vf5$/,/^vaddw\.x vf5,vf5,vf5$/,/^qmfc2 v0,vf5$/,/^mtc1 v0,f\d+$/])],
  ['sign',(ops,lo)=>ops.some((s,i)=>{
    const r=/^sll (\w+),\1,0x0$/.exec(s)?.[1],done='0x'+(lo+4*(i+6)).toString(16).padStart(8,'0')
    return r&&ops[i+1]==='beq '+r+',zero,'+done&&ops[i+2]==='nop'&&ops[i+3]==='bltzl '+r+','+done&&
      ops[i+4]==='addi '+r+',zero,-0x1'&&ops[i+5]==='addi '+r+',zero,0x1'
  })],
  ['translate',ops=>ops.some((s,i)=>{
    const m=/^lqc2 vf4,0x30\((\w+)\)$/.exec(ops[i+1]||'')?.[1],d=/^sq t7,0x0\((\w+)\)$/.exec(ops[i+4]||'')?.[1]
    return m&&d&&/^lqc2 vf5,0x0\(\w+\)$/.test(s)&&[`lq t7,0x0(${m})`,`lq t6,0x10(${m})`,`sq t7,0x0(${d})`,
      'vadd.xyz vf4,vf4,vf5',`sq t6,0x10(${d})`,`lq t7,0x20(${m})`,`sq t7,0x20(${d})`,`sqc2 vf4,0x30(${d})`]
      .every((op,k)=>ops[i+2+k]===op)
  })]
])
const operations=new Map([
  ['packet',['lq','sq']],
  ['direction',['lqc2','vsub.xyz','sqc2']],
  ['gwide',['multu','mfhi','mflo']],
  ['screen',['lqc2','vmulax.xyzw','vmadday.xyzw','vmaddaz.xyzw','vmaddw.xyzw','vclipw.xyz','vdiv']],
  ['gmult',['mult','mflo']],
  ['wordfloat',['lwc1','cvt.s.W']],
  ['xzmetric',['lqc2','vsub.xz','vmul.xz','vaddz.x','qmfc2','mtc1','sw']],
  ['select',['movz']],
  ['interleave',['pextlh','sd']],
  ['gfill',['pcpyh']],
  ['sqrtnorm',['lqc2','vaddy.x','vaddz.x','vsqrt','vaddq.x','vdiv','vsub.xyzw','sqc2']],
  ['gzero',['clear','sq']],
  ['weighted',['lqc2','qmtc2','vmulax.xyzw','vmaddx.xyzw','sqc2']],
  ['point',['lqc2','vmulax.xyzw','vmadday.xyzw','vmaddaz.xyzw','vmaddw.xyzw','sqc2']],
  ['gfifo',['lq','sq']],
  ['planar',['lwc1','sub.S','mula.S','madd.S','sqrt.S']],
  ['gmmi',['lq']],
  ['gvureset',['cfc2','ori','ctc2','sync']],
  ['fpr',['mtc1']],
  ['xyzscale',['lqc2','sqc2']],
  ['product',['mul.S']],
  ['gblock',['lq','sq']],
  ['veccopy',['lqc2','sqc2']],
  ['qvec',['lqc2']],
  ['quat',['lqc2','vmr32.xyzw','vsub.xyzw','vadd.xyzw','vmul.xyz','vopmula.xyz','vmaddw.xyz',
    'vmsubw.xyz','vsuby.x','vaddz.y','vaddy.z','vsubz.x','vsubx.y','vaddz.x','vaddx.z','vsubz.y',
    'vsubx.z','vaddy.x','vaddx.y','vsuby.z','sqc2']],
  ['bytesub',['lq','pextlb','pextub','psubh','pnor','psrlh','pmaxh','pminh','ppacb','sq']],
  ['byteblend',['lq','pextlb','psubh','pmulth','pextub','pmfhl.sh','psrah','paddh','pnor','psrlh','pmaxh','pminh','ppacb','sq']],
  ['gproject',['lqc2','vmulax.xyzw','vmadday.xyzw','vmaddaz.xyzw','vmaddw.xyzw','vdiv','vmulq.xyz','vftoi4.xyzw','sqc2']],
  ['floatword',['mfc1']],
  ['fixed4',['qmtc2','qmfc2']],
  ['scale',['mfc1','lqc2','qmtc2','sqc2']],
  ['projection',['lqc2','vmulax.xyzw','vmadday.xyzw','vmaddaz.xyzw','vmaddw.xyzw','vdiv',
    'vmulq.xyz','vftoi4.xyw','vftoi0.z','sqc2','qmfc2','pexch','pextuw','pextlw']],
  ['minword',['pminw']],
  ['gmatrix',['sqc2']],
  ['gvec',['lqc2','mfc1','qmtc2','sqc2']],
  ['aligned',['lq','sq']],
  ['divide',['lqc2','mfc1','qmtc2','vdiv','sqc2']],
  ['integer',['slt','movn']],
  ['transform',['lqc2','vmulax.xyzw','vmadday.xyzw','vmaddaz.xyzw','vmaddw.xyzw','sqc2']],
  ['dot',['lqc2','vaddy.x','vaddz.x','qmfc2','mtc1']],
  ['relative',['lqc2','vsub.xyz','sqc2']],
  ['displacement',['lqc2','vsub.xyz','sqc2']],
  ['blend4',['vsubx.w','vmulax.xyzw','vmaddw.xyzw','sqc2']],
  ['offset',['lqc2','vadd.xyzw','sqc2']],
  ['length',['lwc1','mula.S','madd.S','sqrt.S']],
  ['metric',['vsub.xyz','vmul.xyz','vaddz.x','vaddy.x','qmfc2','mtc1','sw']],
  ['cross',['vopmula.xyz','vopmsub.xyz','vsub.w','sqc2']],
  ['transpose',['pextlw','pextuw','pcpyld','pcpyud','lq','sq']],
  ['rigid',['pextlw','pextuw','pcpyld','pcpyud','qmtc2','vmulax.xyz','vmadday.xyz','vmaddz.xyz','vsub.xyz','sqc2']]
])
function prepare(j,options,tool,linked,src,expected){
  const {selected}=selection(j,options,tool,expected)
  const p=selected[0]
  if(!p){
    if(src)for(const {name} of profiles.values())assert(!src.includes(name),'Missing PS2 helper profile for '+name)
    return {input:src}
  }
  assert(Buffer.isBuffer(src)&&!src.includes(0),'Expected C source')
  const clean=src.toString('utf8').replace(/\\\r?\n/g,'').replace(/\/\*[\s\S]*?\*\/|\/\/[^\r\n]*/g,' ')
  assert(!/[#"\\]|\b(?:__asm__?|asm|__emit|__I_\w+|_Pragma)\b/.test(clean),
    'Hardware candidates may only call the supplied helpers from ordinary C')
  if(p.kind==='syscall'){
    assert.equal(linked,false,'Use test for a standalone kernel trap')
    const abi=/^\s*int\s+FUN_([a-f0-9]{8})\s*\(\s*int\s+a0\s*,\s*int\s+a1\s*,\s*int\s+a2\s*,\s*int\s+a3\s*\)\s*\{\s*return\s+sh3_ee_syscall\s*\(\s*(-?(?:0|[1-9]\d*|0x[0-9a-fA-F]+))\s*,\s*a0\s*,\s*a1\s*,\s*a2\s*,\s*a3\s*\)\s*;\s*\}\s*$/.exec(clean)
    assert(abi&&abi[1]===j.id,'Use the target name and forward the four raw ABI arguments')
    const service=(abi[2][0]==='-'?-1:1)*Number(abi[2].replace(/^-/,''))
    assert(service>=-32768&&service<=32767,'Expected a signed 16-bit service number')
  }
  const headers=selected.map(h=>{
    if(h.kind==='packet'){
      const ops=j.ops.map(s=>s.replace(/^_/,''))
      for(let rows=1;rows<=4;rows++){
        if(!new RegExp('\\bsh3_packet_copy'+rows+'\\s*\\(').test(clean))continue
        for(const reg of ['a2','a3','t0','t1'].slice(0,rows))for(const op of ['lq','sq'])
          assert(ops.some(s=>s.startsWith(op+' '+reg+',')),'Missing packet row '+op+' '+reg)
      }
    }
    if(h.kind==='gwide'){
      const ops=j.ops.map(s=>s.replace(/^_/,''))
      assert(ops.some((s,i)=>{
        if(!/^multu \w+,\w+$/.test(s))return false
        let hi=false,lo=false
        for(const next of ops.slice(i+1)){
          if(/^(?:mt(?:hi|lo)|multu?|divu?|madd[au]?|msubu?|jalr?) /.test(next))break
          if(next.startsWith('mfhi '))hi=true
          if(next.startsWith('mflo '))lo=true
          if(hi&&lo)return true
        }
        return false
      }),'Missing both halves of one unsigned product')
    }
    if(h.kind==='gate'){
      for(const [test,instruction] of [['enable','movz'],['disable','movn']]){
        if(!new RegExp('\\bsh3_gate_'+test+'\\s*\\(').test(clean))continue
        const clear=new RegExp('^_?'+instruction+' \\w+,zero,\\w+$')
        assert(j.ops.some(op=>clear.test(op)),'Missing '+instruction+' word clear')
      }
    }
    if(h.kind==='screen'){
      const ops=j.ops.map(s=>s.replace(/^_/,''))
      const has=name=>new RegExp('\\bsh3_screen_'+name+'\\s*\\(').test(clean)
      assert(has('load')&&has('point')&&(has('flags')||has('store')||has('q')),
        'Load both matrices and consume the projected point')
      assert(ops.includes('vwaitq')&&ops.includes('vclipw.xyz vf7,vf7')&&
        Array.from({length:8},(_,i)=>24+i).every(n=>ops.some(op=>op.startsWith('lqc2 vf'+n+',')))&&
        ['vmulax.xyzw','vmadday.xyzw','vmaddaz.xyzw','vmaddw.xyzw'].every(op=>
          ops.filter(s=>s.startsWith(op+' ')).length>=2),'Missing paired screen and clip transforms')
      assert(has('uv')===has('stq'),'Texture inputs need both load and perspective correction')
      if(has('store')||has('mark'))assert(has('fixed'),'Convert the projected position before packing it')
      if(has('flags'))assert(ops.some(s=>/^cfc2 \w+,vc2$/.test(s)),'Missing clip history read')
      for(const [name,required] of Object.entries({uv:['vmulq.xy','vaddq.z','sqc2'],
        fixed:['vmulq.xyz','vftoi4.xyz'],store:['sqc2'],mark:['ctc2','vmfir.w'],q:['vaddq.x','qmfc2','mtc1']}))
        if(has(name))for(const operation of required)
          assert(ops.some(s=>s.startsWith(operation+' ')),'Missing screen operation '+operation)
    }
    if(h.kind==='gmult'){
      const ops=j.ops.map(s=>s.replace(/^_/,''))
      assert(ops.some((s,i)=>{
        if(!/^mult \w+,\w+$/.test(s))return false
        const read=ops.slice(i+1).find(op=>/^(?:mflo|mtlo|multu?|divu?|madd[au]?|msubu?|jalr?) /.test(op))
        return read?.startsWith('mflo ')
      }),'Missing signed multiply into LO followed by its read')
    }
    if(h.kind==='wordfloat'){
      const ops=j.ops.map(s=>s.replace(/^_/,''))
      assert(ops.some((s,i)=>{
        const reg=/^lwc1 (f\d+),/.exec(s)?.[1]
        if(!reg)return false
        const use=ops.slice(i+1).find(op=>op.split(/[ ,]/).includes(reg))
        return use==='cvt.s.W '+reg+','+reg
      }),'Missing in-place conversion of a loaded word')
    }
    if(h.kind==='xzmetric'){
      const ops=j.ops.map(s=>s.replace(/^_/,''))
      assert(ops.filter(op=>op.startsWith('lqc2 ')).length>=2&&
        ops.includes('mtc1 t0,f12')&&ops.some(op=>op.startsWith('sw t0,')),
        'Missing horizontal distance operands or scalar destinations')
    }
    if(h.kind==='interleave'){
      const ops=j.ops.map(s=>s.replace(/^_/,''))
      // Accept adjacent pairs in a burst as well as a single interleave.
      // Repacking the result with PEXTLW would discard both high fields.
      assert(ops.some((op,i)=>{
        const dest=/^pextlh (\w+),/.exec(op)?.[1]
        if(!dest||dest==='zero')return false
        for(let n=i+1;n<ops.length;n++){
          const next=ops[n]
          if(next.startsWith('sd '+dest+','))return true
          if(!/^(pextlh |sd |jr ra$)/.test(next)||next.startsWith('pextlh '+dest+','))return false
        }
        return false
      }),'Missing full-width interleave store')
    }
    if(h.kind==='gfill'){
      assert(/\bsh3_gfill_half\s*\(/.test(clean),'Expected a halfword broadcast')
      if(/\bsh3_gfill_store\s*\(/.test(clean))
        for(const instruction of ['pcpyld','sq'])
          assert(j.ops.some(s=>s.replace(/^_/,'').startsWith(instruction+' ')),'Missing repeated fill '+instruction)
    }
    if(h.kind==='sqrtnorm'){
      const ops=j.ops.map(s=>s.replace(/^_/,''))
      const timed=ops.some((s,i)=>{
        const lane=/^vsqrt Q,(vf\d+)x$/.exec(s)?.[1]
        return lane&&ops[i+1]==='vwaitq'&&ops[i+2]==='vaddq.x '+lane+',vf0,Q'&&
          ops[i+3]==='vnop'&&ops[i+4]==='vnop'&&ops[i+5]==='vdiv Q,vf0w,'+lane+'x'&&
          ops[i+6]?.startsWith('vsub.xyzw ')&&ops[i+7]==='vwaitq'
      })
      assert(timed,'Missing square root and reciprocal dependency')
      assert(['xyz','xyzw'].some(mask=>ops.some(s=>s.startsWith('vmul.'+mask+' '))&&
        ops.some(s=>s.startsWith('vmulq.'+mask+' '))&&(mask==='xyz'||ops.some(s=>s.startsWith('vaddw.x ')))),
        'Missing matching vector normalization mask')
    }
    if(h.kind==='gzero'){
      const ops=j.ops.map(s=>s.replace(/^_/,''))
      assert(ops.some((op,i)=>{
        const dest=/^clear ([avst]\d+|gp|fp|ra)$/.exec(op)?.[1]
        return dest&&ops.slice(i+1).some(s=>s.startsWith('sq '+dest+','))
      }),'Missing packed integer clear and store')
    }
    if(h.kind==='weighted')
      assert(j.ops.filter(s=>/^_?qmtc2 /.test(s)).length>=2,'Missing independent vector coefficients')
    if(h.kind==='point')
      assert(j.ops.some(s=>/^_?vmaddw\.xyzw vf\d+,vf\d+,vf0$/.test(s)),'Expected homogeneous W from vf0')
    if(h.kind==='planar'){
      const reads=j.ops.map(s=>/^_?lwc1 f\d+,(-?(?:0x)?[\da-f]+)\((\w+)\)$/i.exec(s)).filter(Boolean)
      const offset=r=>parseInt(r[1],/^(-?)0x/i.test(r[1])?16:10)
      const pairs=reads.filter(a=>reads.some(b=>a[2]===b[2]&&offset(b)===offset(a)+4))
      assert(pairs.length>=2,'Missing two XY component pairs')
    }
    if(h.kind==='gmmi'){
      const ops={load:['lq'],store:['sq'],repeat:['pcpyld'],xor:['pxor'],not:['pnor'],and:['pand'],
        subb:['psubb'],subw:['psubw'],fold:['pcpyud','or']}
      for(const [suffix,required] of Object.entries(ops)){
        if(!new RegExp('\\bsh3_mmi_'+suffix+'\\s*\\(').test(clean))continue
        for(const instruction of required)
          assert(j.ops.some(s=>s.replace(/^_/,'').startsWith(instruction+' ')),'Missing packed GNU '+instruction)
      }
    }
    if(h.kind==='gvureset'){
      const ops=j.ops.map(s=>s.replace(/^_/,''))
      for(const [unit,mask] of [[0,'0x2'],[1,'0x200']]){
        if(!new RegExp('\\bsh3_gvu_reset'+unit+'\\s*\\(').test(clean))continue
        assert(ops.some((op,i)=>{
          const read=/^cfc2 (\w+),vc12$/.exec(op)
          if(!read)return false
          const r=read[1],at=ops[i+1]==='nop'?i+2:i+1
          return ops[at]==='ori '+r+','+r+','+mask&&ops[at+1]==='ctc2 '+r+',vc12'&&ops[at+2]==='sync 0x10'
        }),'Missing coprocessor reset for VU'+unit)
      }
    }
    if(h.kind==='fpr'&&/\bsh3_fpr_convert\s*\(/.test(clean))
      assert(j.ops.some(s=>/^_?cvt\.s\.W /.test(s)),'Missing signed word conversion')
    if(h.kind==='xyzscale'){
      const kinds={axes:['vmul.xyz'],reciprocal:['lui','mtc1','div.S','mfc1','qmtc2','vmulx.xyz']}
      for(const [operation,required] of Object.entries(kinds)){
        if(!new RegExp('\\bsh3_xyzscale_'+operation+'\\s*\\(').test(clean))continue
        for(const instruction of required)
          assert(j.ops.some(s=>s.replace(/^_/,'').startsWith(instruction+' ')),'Missing XYZ scaling '+instruction)
      }
    }
    if(h.kind==='qvec'){
      const kinds={decode15:['vitof15.xyzw','sqc2'],quantize4:['vftoi4.xyzw','vitof4.xyzw','sqc2'],
        squared3:['vmove.xyzw','vmul.xyz','vaddy.x','vaddz.x','qmfc2','mtc1']}
      for(const [suffix,required] of Object.entries(kinds)){
        if(!new RegExp('\\bsh3_qvec_'+suffix+'\\s*\\(').test(clean))continue
        for(const instruction of required)
          assert(j.ops.some(s=>s.replace(/^_/,'').startsWith(instruction+' ')),'Missing quantized vector '+instruction)
      }
    }
    if(h.kind==='packpair'){
      for(const [suffix,instruction] of [['halves','pextlh'],['words','pextlw']]){
        if(!new RegExp('\\bsh3_pack_'+suffix+'\\s*\\(').test(clean))continue
        assert(j.ops.some(s=>s.replace(/^_/,'').startsWith(instruction+' ')),'Missing pair '+instruction)
      }
    }
    if(h.kind==='gproject'){
      assert(j.ops.some(op=>/^_?vwaitq$/.test(op)),'Missing GNU perspective quotient wait')
      for(const name of ['load','point'])
        assert(new RegExp('\\bsh3_gproject_'+name+'\\s*\\(').test(clean),'Missing GNU projection '+name)
    }
    if(h.kind==='fixed4'){
      const kinds={to_float:['vitof4.x','mtc1'],from_float:['mfc1','vftoi4.x'],from_bits:['vftoi4.x']}
      for(const [suffix,required] of Object.entries(kinds)){
        if(!new RegExp('\\bsh3_fixed4_'+suffix+'\\s*\\(').test(clean))continue
        for(const instruction of required)
          assert(j.ops.some(s=>s.replace(/^_/,'').startsWith(instruction+' ')),'Missing scalar fixed-point '+instruction)
      }
    }
    if(h.kind==='scale'){
      for(const mask of ['xyz','xyzw']){
        if(!new RegExp('\\bsh3_scale_'+mask+'\\s*\\(').test(clean))continue
        assert(j.ops.some(op=>op.replace(/^_/,'').startsWith('vmulx.'+mask+' ')),'Missing vector scale '+mask)
      }
    }
    if(h.kind==='projection')
      assert(j.ops.some(op=>/^_?vwaitq$/.test(op)),'Missing perspective quotient wait')
    if(h.kind==='gmatrix'){
      const kinds={identity:['vsub.xyzw','vadd.w','vmr32.xyzw'],
        translate:['lqc2','lq','vadd.xyz','sq'],
        inverse:['lqc2','lq','sq','vmove.xyzw','vsub.xyz','qmfc2','pextlw','pextuw','pcpyld','pcpyud',
          'qmtc2','vmulax.xyz','vmadday.xyz','vmaddz.xyz']}
      for(const [op,required] of Object.entries(kinds)){
        if(!new RegExp('\\bsh3_gmatrix_'+op+'\\s*\\(').test(clean))continue
        for(const instruction of required)
          assert(j.ops.some(s=>s.replace(/^_/,'').startsWith(instruction+' ')),'Missing matrix '+instruction)
      }
    }
    if(h.kind==='packed'||h.kind==='fixed'){
      const ops=h.kind==='packed'?{max:'pmaxw',not:'pnor',and:'pand',or:'por'}:{4:'vftoi4.xyz',12:'vftoi12.xyz'}
      for(const [suffix,operation] of Object.entries(ops)){
        if(!new RegExp('\\b'+h.name+suffix+'\\s*\\(').test(clean))continue
        assert(j.ops.some(op=>op.replace(/^_/,'').startsWith(operation+' ')),'Missing '+operation)
      }
    }
    if(h.kind==='gvec'){
      const kinds={scale3:['vmulx.xyz'],scale4:['vmulx.xyzw'],
        mix3:['vmove.w','vsub.x','vmulax.xyz','vmaddx.xyz'],mix4:['vsub.x','vmulax.xyzw','vmaddx.xyzw'],
        clamp4:['vmaxx.xyzw','vminibcx.xyzw']}
      for(const [op,required] of Object.entries(kinds)){
        if(!new RegExp('\\bsh3_gvec_'+op+'\\s*\\(').test(clean))continue
        for(const instruction of required)
          assert(j.ops.some(s=>s.replace(/^_/,'').startsWith(instruction+' ')),'Missing vector '+instruction)
      }
    }
    if(h.kind==='aligned'){
      const rows=/\bsh3_aligned_matrix\s*\(/.test(clean)?4:1
      for(const op of ['lq','sq'])
        assert(j.ops.filter(s=>s.replace(/^_/,'').startsWith(op+' ')).length>=rows,'Missing aligned rows')
    }
    if(h.kind==='divide'){
      assert(j.ops.some(op=>/^_?vwaitq$/.test(op)),'Missing vector quotient wait')
      for(const [n,mask] of [[3,'xyz'],[4,'xyzw']]){
        if(new RegExp('\\bsh3_divide'+n+'\\s*\\(').test(clean))
          assert(j.ops.some(op=>op.replace(/^_/,'').startsWith('vmulq.'+mask+' ')),'Missing reciprocal scale '+mask)
      }
    }
    if(h.kind==='cache'){
      for(const [suffix,mnemonic] of Object.entries({tag:'DXLTG',writeback_invalidate:'DXWBIN',invalidate:'DXIN',flush_line:'DHWBIN'})){
        if(!new RegExp('\\bsh3_cache_'+suffix+'\\s*\\(').test(clean))continue
        assert(j.ops.some(op=>op.replace(/^_/,'').startsWith('cache '+mnemonic+',')),'Missing cache '+mnemonic)
        if(suffix==='tag')assert(j.ops.some(op=>/^_?mfc0 \w+,TagLo$/.test(op)),'Missing EE tag read')
        if(suffix==='flush_line')assert(selected.some(p=>p.kind==='sync'),'Pair cache hit operations with --ps2-sync')
      }
    }
    if(h.kind==='dot'&&!expected?.some(p=>p.context&&p.hardware?.kind.split('-').includes('dot'))){
      if(/\bsh3_dot3\s*\(/.test(clean))assert(j.ops.some(op=>/^_?vmul\.xyz /.test(op)),'Missing XYZ product')
      if(/\bsh3_dot4\s*\(/.test(clean))assert(j.ops.some(op=>/^_?vmul\.xyzw /.test(op))&&
        j.ops.some(op=>/^_?vaddw\.x /.test(op)),'Missing XYZW reduction')
    }
    if(h.kind==='status'){
      if(/\bsh3_status_read\s*\(/.test(clean))assert(j.ops.some(op=>/^_?mfc0 \w+,Status$/.test(op)),'Missing EE status read')
      if(/\bsh3_status_enable\s*\(/.test(clean))assert(j.ops.some(op=>/^_?ei$/.test(op)),'Missing EE interrupt enable')
      if(/\bsh3_status_disable\s*\(/.test(clean))assert(j.ops.some(op=>/^_?di$/.test(op))&&j.ops.some(op=>/^_?sync 0x10$/.test(op)),'Missing EE interrupt disable and sync.p')
    }
    if(h.kind==='sync'&&/\bsh3_ee_sync_enable\s*\(/.test(clean))
      assert(j.ops.some(op=>/^_?ei$/.test(op)),'Missing EE interrupt enable')
    const buf=header(h)
    const calls=[...buf.toString().matchAll(/\b(sh3_\w+)\s*\(/g)].map(m=>m[1])
    assert(calls.some(name=>new RegExp('\\b'+name+'\\s*\\(').test(clean)),'Use the supplied '+h.name+' operation')
    return Buffer.concat([buf,Buffer.from('\n')])
  })
  const input=Buffer.concat([...headers,src])
  const proof={kind:selected.map(h=>h.kind).join('-'),header:p.file,sha256:p.digest,translationUnit:sha(input)}
  if(selected.length>1)proof.additional=selected.slice(1).map(h=>({header:h.file,sha256:h.digest}))
  return {input,proof}
}
function verify(j,receipt,tool,src,expected){
  const {proof}=prepare(j,receipt.options,tool,receipt.linked,src,expected)
  assert.deepEqual(receipt.hardware,proof,'PS2 helper evidence does not agree with source and compiler profile')
}
module.exports={selection,prepare,verify,recoveryFiles}
