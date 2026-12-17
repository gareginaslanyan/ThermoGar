// rea decompile_all
// name: std::__timepunct<char>::_M_initialize_timepunct
// address: 0x47aa40
// body: available
// range: 0x47aa40-0x47ad67 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::__timepunct<char>::_M_initialize_timepunct(int*) */

void __cdecl std::__timepunct<char>::_M_initialize_timepunct(int *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)param_1[2];
  if (puVar1 == (undefined4 *)0x0) {
    puVar1 = operator_new(200);
    puVar1[1] = 0;
    puVar1[0x20] = 0;
    *puVar1 = &PTR____timepunct_cache_004c6578;
    puVar1[2] = 0;
    puVar1[3] = 0;
    puVar1[4] = 0;
    puVar1[5] = 0;
    puVar1[6] = 0;
    puVar1[7] = 0;
    puVar1[8] = 0;
    puVar1[9] = 0;
    puVar1[10] = 0;
    puVar1[0xb] = 0;
    puVar1[0xc] = 0;
    puVar1[0xd] = 0;
    puVar1[0xe] = 0;
    puVar1[0xf] = 0;
    puVar1[0x10] = 0;
    puVar1[0x11] = 0;
    puVar1[0x12] = 0;
    puVar1[0x13] = 0;
    puVar1[0x14] = 0;
    puVar1[0x15] = 0;
    puVar1[0x16] = 0;
    puVar1[0x17] = 0;
    puVar1[0x18] = 0;
    puVar1[0x19] = 0;
    puVar1[0x1a] = 0;
    puVar1[0x1b] = 0;
    puVar1[0x1c] = 0;
    puVar1[0x1d] = 0;
    puVar1[0x1e] = 0;
    puVar1[0x1f] = 0;
    puVar1[0x21] = 0;
    puVar1[0x22] = 0;
    puVar1[0x23] = 0;
    puVar1[0x24] = 0;
    puVar1[0x25] = 0;
    puVar1[0x26] = 0;
    puVar1[0x27] = 0;
    puVar1[0x28] = 0;
    puVar1[0x29] = 0;
    puVar1[0x2a] = 0;
    puVar1[0x2b] = 0;
    puVar1[0x2c] = 0;
    puVar1[0x2d] = 0;
    puVar1[0x2e] = 0;
    puVar1[0x2f] = 0;
    puVar1[0x30] = 0;
    *(undefined1 *)(puVar1 + 0x31) = 0;
    param_1[2] = (int)puVar1;
  }
  puVar1[2] = "%m/%d/%y";
  puVar1[0x20] = "August";
  puVar1[0x21] = "September";
  puVar1[0x22] = "October";
  puVar1[3] = "%m/%d/%y";
  puVar1[4] = "%H:%M:%S";
  puVar1[5] = "%H:%M:%S";
  puVar1[6] = &DAT_004c4dd1;
  puVar1[7] = &DAT_004c4dd1;
  puVar1[8] = &DAT_004c4dd2;
  puVar1[9] = &DAT_004c4dd5;
  puVar1[10] = &DAT_004c4dd1;
  puVar1[0xb] = "Sunday";
  puVar1[0xc] = "Monday";
  puVar1[0xd] = "Tuesday";
  puVar1[0xe] = "Wednesday";
  puVar1[0xf] = "Thursday";
  puVar1[0x10] = "Friday";
  puVar1[0x11] = "Saturday";
  puVar1[0x12] = &PTR_DAT_004c4e11;
  puVar1[0x13] = &PTR_DAT_004c4e15;
  puVar1[0x14] = &PTR_DAT_004c4e19;
  puVar1[0x15] = &PTR_DAT_004c4e1d;
  puVar1[0x16] = &PTR_DAT_004c4e21;
  puVar1[0x17] = &PTR_DAT_004c4e25;
  puVar1[0x18] = &PTR_DAT_004c4e29;
  puVar1[0x19] = "January";
  puVar1[0x1a] = "February";
  puVar1[0x1b] = "March";
  puVar1[0x1c] = "April";
  puVar1[0x1d] = &PTR_DAT_004c4e4a;
  puVar1[0x1e] = &DAT_004c4e4e;
  puVar1[0x1f] = &DAT_004c4e53;
  puVar1[0x23] = "November";
  puVar1[0x24] = "December";
  puVar1[0x25] = &PTR_DAT_004c4dc4;
  puVar1[0x26] = &PTR_DAT_004c4e58;
  puVar1[0x27] = &PTR_DAT_004c4e5c;
  puVar1[0x28] = &PTR_DAT_004c4e60;
  puVar1[0x29] = &PTR_DAT_004c4e4a;
  puVar1[0x2a] = &PTR_DAT_004c4e64;
  puVar1[0x2b] = &PTR_DAT_004c4e68;
  puVar1[0x2c] = &PTR_DAT_004c4e6c;
  puVar1[0x2d] = &PTR_DAT_004c4e70;
  puVar1[0x2e] = &PTR_DAT_004c4e74;
  puVar1[0x2f] = &PTR_DAT_004c4e78;
  puVar1[0x30] = &PTR_DAT_004c4e7c;
  return;
}

