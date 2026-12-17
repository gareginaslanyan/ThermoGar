// rea decompile_all
// name: open_close
// address: 0x46af4e
// body: available
// range: 0x46af4e-0x46b1b5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* open_close */

void __cdecl open_close(char param_1,int param_2)

{
  undefined1 local_61c [512];
  undefined1 local_41c [512];
  undefined1 local_21c [527];
  char local_d;
  
  local_d = param_1;
  if (param_1 == 'O') {
    strcpy(local_21c,_path_for_solver);
    strcat(local_21c,"temp/fort.11");
    _fort11 = fopen(local_21c,&DAT_004c3f2d);
    strcpy(local_41c,_path_for_solver);
    strcat(local_41c,"temp/temp.out");
    _temp = fopen(local_41c,&DAT_004c3f2d);
    if (param_2 == 3) {
      strcpy(local_61c,_path_for_solver);
      strcat(local_61c,"temp/pre_scheil.out");
      _stream = fopen(local_61c,&DAT_004c3f2d);
    }
    else {
      strcpy(local_61c,_path_for_solver);
      strcat(local_61c,"temp/summary.out");
      _stream = fopen(local_61c,&DAT_004c3f2d);
    }
    if ((((param_2 == 1) || (param_2 == 2)) || (param_2 == 3)) || (param_2 == 0xb)) {
      strcpy(local_61c,_path_for_solver);
      strcat(local_61c,"temp/phase_bound.out");
      _pb_out = fopen(local_61c,&DAT_004c3f2d);
    }
    if ((param_2 == 6) || (param_2 == 7)) {
      strcpy(local_61c,_path_for_solver);
      strcat(local_61c,"temp/phase_bound.out");
      _dg_out = fopen(local_61c,&DAT_004c3f2d);
    }
  }
  if (local_d == 'C') {
    fclose(_fort11);
    fclose(_temp);
    fclose(_stream);
    if (_pb_out != 0) {
      fclose(_pb_out);
      _pb_out = 0;
    }
    if (_dg_out != 0) {
      fclose(_dg_out);
      _dg_out = 0;
    }
  }
  return;
}

