// rea decompile_all
// name: s_to_c
// address: 0x45d37e
// body: available
// range: 0x45d37e-0x45d4b1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* s_to_c */

undefined4 __cdecl s_to_c(void)

{
  s_to_c::ispe = 0;
  s_to_c::off1 = 0;
  for (s_to_c::iphs = 1; s_to_c::iphs <= _npha2; s_to_c::iphs = s_to_c::iphs + 1) {
    if (((&_phapre)[s_to_c::iphs] == 1) || ((_npha == 1 && ((&_phapre)[s_to_c::iphs] == -1)))) {
      for (s_to_c::ispec = 1; s_to_c::ispec <= *(int *)(&_specie + s_to_c::iphs * 0x168);
          s_to_c::ispec = s_to_c::ispec + 1) {
        s_to_c::ispe = s_to_c::ispec + s_to_c::off1;
        *(undefined8 *)(&_conc + s_to_c::ispe * 8) = 0;
      }
      for (s_to_c::ispec = 1; s_to_c::ispec <= *(int *)(&_numspe + s_to_c::iphs * 4);
          s_to_c::ispec = s_to_c::ispec + 1) {
        *(undefined8 *)
         (&_conc + (*(int *)(&_specie + (s_to_c::iphs * 0x5a + s_to_c::ispec) * 4) + s_to_c::off1) *
                   8) = *(undefined8 *)(&_sitefr + (s_to_c::iphs * 0x5a + s_to_c::ispec) * 8);
      }
      s_to_c::off1 = s_to_c::off1 + *(int *)(&_specie + s_to_c::iphs * 0x168);
    }
  }
  return 0;
}

