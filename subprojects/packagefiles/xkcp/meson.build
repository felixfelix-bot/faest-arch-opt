project('xkcp', 'c')

keccak_include_dirs = [
  '.',
  'lib/common/',
  'lib/high/Keccak/',
  'lib/high/Keccak/FIPS202/',
  'lib/low/common/',
  'lib/low/KeccakP-1600/common/',
]

keccak_sources = [
  'lib/high/Keccak/FIPS202/KeccakHash.c',
  'lib/high/Keccak/KeccakSponge.c',
]
keccak_generic_include_dirs = [
  'lib/low/KeccakP-1600/plain-64bits/',
  'lib/low/KeccakP-1600/plain-64bits/SnP/',
  'lib/low/KeccakP-1600-times4/fallback-on1/',
]
keccak_generic_sources = [
  'lib/low/KeccakP-1600/plain-64bits/KeccakP-1600-opt64.c',
  'lib/low/KeccakP-1600-times4/fallback-on1/KeccakP-1600-times4-on1.c',
]
keccak_asm_sources = []
keccak_avx2_include_dirs = [
  'lib/low/KeccakP-1600/AVX2/',
  'lib/low/KeccakP-1600/AVX2/SnP/',
  'lib/low/KeccakP-1600-times4/AVX2/',
  'lib/low/KeccakP-1600-times4/AVX2/SnP/',
]
keccak_avx2_sources = [
  'lib/low/KeccakP-1600/AVX2/KeccakP-1600-AVX2.s',
  'lib/low/KeccakP-1600-times4/AVX2/KeccakP-1600-times4-AVX2.c',
]

if host_machine.cpu_family() == 'x86_64'
  # The AVX2 code needs these. faest-arch-opt can't set them for us with add_global_arguments()
  # when it is itself a subproject, so set them here, as faest-arch-opt does for itself.
  add_project_arguments('-march=native', '-mtune=native', language : 'c')
  keccak_include_dirs += keccak_avx2_include_dirs
  keccak_sources += keccak_avx2_sources
elif host_machine.cpu_family() == 'aarch64'
  # Keccak-p[1600]: plain 64-bit C. Keccak-p[1600]x4: with the ARMv8.4-A SHA3 instructions, two
  # NEON+SHA3 x2 permutations; without them, the scalar+NEON hybrid x4 core (which is faster than
  # pure-NEON x2). Both are faster than four serial permutations (fallback-on1).
  keccak_include_dirs += [
    'lib/low/KeccakP-1600/plain-64bits/',
    'lib/low/KeccakP-1600/plain-64bits/SnP/',
  ]
  keccak_sources += 'lib/low/KeccakP-1600/plain-64bits/KeccakP-1600-opt64.c'
  if meson.get_compiler('c').get_define('__ARM_FEATURE_SHA3') != ''
    keccak_include_dirs += [
      'lib/low/KeccakP-1600-times2/ARMv8A/',
      'lib/low/KeccakP-1600-times4/fallback-on2/',
    ]
    keccak_sources += [
      'lib/low/KeccakP-1600-times2/ARMv8A/KeccakP-1600-times2-armv8a-neon.c',
      'lib/low/KeccakP-1600-times4/fallback-on2/KeccakP-1600-times4-on2.c',
    ]
    keccak_asm_sources += [
      'lib/low/KeccakP-1600-times2/ARMv8A/KeccakP-1600-inplace-pl2-armv8a-neon.s',
      'lib/low/KeccakP-1600-times2/ARMv8A/KeccakP-1600-times2-x2-v84a-asm.s',
    ]
  else
    keccak_include_dirs += 'lib/low/KeccakP-1600-times4/ARMv8A/'
    keccak_sources += 'lib/low/KeccakP-1600-times4/ARMv8A/KeccakP-1600-times4-armv8a.c'
    keccak_asm_sources += 'lib/low/KeccakP-1600-times4/ARMv8A/KeccakP-1600-times4-x4-v8a-asm.s'
  endif
else
  # portable generic C backend. Xtensa needs -mlongcalls and
  # -mtext-section-literals (the plain-64bits Keccak exceeds the call/jump and
  # literal ranges), and -O2 rather than -O3 (at -O3 the assembler fails with
  # "cannot find suitable trampoline").
  add_project_arguments('-mlongcalls', '-mtext-section-literals', '-O2', language : 'c')
  keccak_include_dirs += keccak_generic_include_dirs
  keccak_sources += keccak_generic_sources
endif

# Assembly that needs the C preprocessor. Clang preprocesses .s files anyway, but GCC doesn't.
keccak_asm_libs = []
if keccak_asm_sources.length() > 0
  keccak_asm_libs += static_library('xkcp-asm', keccak_asm_sources,
    c_args : ['-x', 'assembler-with-cpp'])
endif

xkcp_lib = static_library('xkcp', keccak_sources,
  include_directories : keccak_include_dirs,
  link_whole : keccak_asm_libs)

xkcp_dep = declare_dependency(
  include_directories : keccak_include_dirs,
  link_with : xkcp_lib
)
