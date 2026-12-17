// rea decompile_all
// name: ingues
// address: 0x44ef9e
// body: available
// range: 0x44ef9e-0x44f3d9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x44f3c3 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0044f01c) */
/* WARNING: Removing unreachable block (ram,0x0044efb8) */
/* WARNING: Removing unreachable block (ram,0x0044f2a9) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* ingues */

undefined4 __cdecl ingues(undefined4 param_1,uint *param_2)

{
  double dVar1;
  double dVar2;
  double local_1c;
  double local_14;
  
  local_14 = 0.0;
  local_1c = 0.0;
  ingues::iphs = ((int)*param_2 >> 0x1f ^ *param_2) - ((int)*param_2 >> 0x1f);
  ingues::isub = 1;
  do {
    if (*(int *)(&_numsl + ingues::iphs * 4) < ingues::isub) {
      return 0;
    }
    ingues::nminsp = 0;
    ingues::nmajsp = 0;
    for (ingues::ispec = 1;
        ingues::ispec <= *(int *)(&_sublat + (ingues::iphs * 5 + ingues::isub) * 4);
        ingues::ispec = ingues::ispec + 1) {
      ingues::ispe = ingues::ispec + *(int *)(&_offset + (ingues::iphs * 5 + ingues::isub) * 4);
      ingues::comnum = *(int *)(&_majarr + (ingues::iphs * 0x5a + ingues::ispe) * 4);
      if (ingues::comnum < 0) {
        ingues::nmajsp = ingues::nmajsp + 1;
      }
      if (0 < ingues::comnum) {
        ingues::nminsp = ingues::nminsp + 1;
      }
      if (ingues::comnum == 0) {
        printf("Error 1!! no value set in array MAJARR(IPHS,ISPE)");
      }
    }
    if (ingues::nmajsp + ingues::nminsp == 1) {
      local_1c = 1.0;
      local_14 = 1.0;
    }
    if (1 < ingues::nmajsp + ingues::nminsp) {
      if (0 < ingues::nmajsp) {
        if (0 < ingues::nminsp) {
          local_1c = __major_species_fraction / (double)ingues::nmajsp;
          local_14 = (1.0 - __major_species_fraction) / (double)ingues::nminsp;
        }
        if (ingues::nminsp == 0) {
          local_1c = 1.0 / (double)ingues::nmajsp;
          local_14 = 0.0;
        }
      }
      if (ingues::nmajsp == 0) {
        local_1c = 0.0;
        if (0 < ingues::nminsp) {
          local_14 = 1.0 / (double)ingues::nminsp;
        }
        if (ingues::nminsp == 0) {
          local_14 = 0.0;
        }
      }
    }
    _runtot = 0.0;
    for (ingues::ispec = 1;
        ingues::ispec <= *(int *)(&_sublat + (ingues::iphs * 5 + ingues::isub) * 4);
        ingues::ispec = ingues::ispec + 1) {
      ingues::ispe = ingues::ispec + *(int *)(&_offset + (ingues::iphs * 5 + ingues::isub) * 4);
      if (*(int *)(&_majarr + (ingues::iphs * 0x5a + ingues::ispe) * 4) < 0) {
        *(double *)(&_sitefr + (ingues::iphs * 0x5a + ingues::ispe) * 8) = local_1c;
      }
      if (0 < *(int *)(&_majarr + (ingues::iphs * 0x5a + ingues::ispe) * 4)) {
        *(double *)(&_sitefr + (ingues::iphs * 0x5a + ingues::ispe) * 8) = local_14;
      }
      if (*(int *)(&_majarr + (ingues::iphs * 0x5a + ingues::ispe) * 4) == 0) {
        printf("Error 2!! no value set in array MAJARR(IPHS,ISPE)");
      }
      _runtot = _runtot + *(double *)(&_sitefr + (ingues::iphs * 0x5a + ingues::ispe) * 8);
    }
    if (0.0 <= _runtot - 1.0) {
      dVar1 = _runtot - 1.0;
    }
    else {
      dVar1 = -(_runtot - 1.0);
    }
    if (__balance_toler < dVar1) {
      dVar2 = _runtot;
      printf("Start point concs sum to: %7.6e\n",_runtot);
      dVar1 = _runtot;
      if (_runtot < 0.0) {
        dVar1 = -_runtot;
      }
      if (__balance_toler <= dVar1) {
        printf("!! ERROR !!\nexiting inguess\n",dVar2);
                    /* WARNING: Subroutine does not return */
        exit(1);
      }
      printf("!! WARNING !!\n",dVar2);
    }
    ingues::isub = ingues::isub + 1;
  } while( true );
}

