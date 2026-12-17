// rea decompile_all
// name: strip_white
// address: 0x46b218
// body: available
// range: 0x46b218-0x46b30c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* strip_white */

void __cdecl strip_white(undefined4 param_1)

{
  uint uVar1;
  int iVar2;
  char local_fc [112];
  char local_8c [116];
  undefined4 local_18;
  uint local_14;
  int local_10;
  
  local_18 = 100;
  local_8c[0] = '\0';
  memset(local_8c + 1,0,99);
  local_fc[0] = '\0';
  memset(local_fc + 1,0,99);
  strcpy(local_8c,param_1);
  local_10 = 0;
  local_14 = 0;
  while( true ) {
    uVar1 = strlen(local_8c);
    if (uVar1 < local_14) break;
    iVar2 = isspace((int)local_8c[local_14]);
    if (iVar2 == 0) {
      local_fc[local_10] = local_8c[local_14];
      local_10 = local_10 + 1;
    }
    local_14 = local_14 + 1;
  }
  strcpy(param_1,local_fc);
  return;
}

