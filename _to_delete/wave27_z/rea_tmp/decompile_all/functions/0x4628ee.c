// rea decompile_all
// name: sparse_
// address: 0x4628ee
// body: available
// range: 0x4628ee-0x462bf3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* sparse_ */

undefined4 __cdecl
sparse_(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,int *param_5)

{
  undefined4 local_18;
  undefined8 local_14;
  undefined8 local_c;
  
  local_c = 0x3e6ad7f29abcaf48;
  local_14 = 0;
  local_18 = 10000;
  for (sparse_::i = 1; sparse_::i <= *param_5; sparse_::i = sparse_::i + 1) {
    for (sparse_::j = 1; sparse_::j <= *param_5; sparse_::j = sparse_::j + 1) {
      *(undefined8 *)(&sparse_::rmat + (sparse_::i * 0x15e + sparse_::j) * 8) =
           *(undefined8 *)((sparse_::i * 0x15e + sparse_::j) * 8 + param_1);
    }
  }
  for (sparse_::i = 1; sparse_::i <= *param_5; sparse_::i = sparse_::i + 1) {
    *(undefined8 *)(sparse_::i * 8 + 0x1b48f18) =
         *(undefined8 *)((sparse_::i * 0x15e + *param_5) * 8 + param_1 + 8);
  }
  for (sparse_::i = 1; sparse_::i <= *param_5; sparse_::i = sparse_::i + 1) {
    if (*(double *)(&sparse_::rmat + sparse_::i * 0xaf8) == 0.0) {
      *(undefined8 *)(&sparse_::rmat + sparse_::i * 0xaf8) = 0x3e6ad7f29abcaf48;
    }
  }
  sprsin_(&sparse_::rmat,0x15e,param_5,&local_14,&sparse_::a,&sparse_::ia,&sparse_::ja);
  _path = 1;
  sparce_ordering_(param_5,&sparse_::ia,&sparse_::ja,&sparse_::a,&sparse_::c,&sparse_::ic,&local_18,
                   &sparse_::equiv_0,&sparse_::path,&sparse_::flag);
  for (sparse_::i = 1; sparse_::i <= *param_5; sparse_::i = sparse_::i + 1) {
    *(undefined4 *)(sparse_::i * 4 + 0x1a45cfc) = *(undefined4 *)(sparse_::i * 4 + 0x19cd26c);
  }
  _path = 5;
  sparce_solver_(param_5,&sparse_::r,&sparse_::c,&sparse_::ic,&sparse_::ia,&sparse_::ja,&sparse_::a,
                 &sparse_::b,param_2,&local_18,&sparse_::equiv_0,&sparse_::equiv_0,&sparse_::esp,
                 &sparse_::path,&sparse_::flag);
  _path = 2;
  sparce_solver_(param_5,&sparse_::r,&sparse_::c,&sparse_::ic,&sparse_::ia,&sparse_::ja,&sparse_::a,
                 &sparse_::b,param_2,&local_18,&sparse_::equiv_0,&sparse_::equiv_0,&sparse_::esp,
                 &sparse_::path,&sparse_::flag);
  return 0;
}

