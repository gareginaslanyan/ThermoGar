// rea decompile_all
// name: std::filebuf::_M_terminate_output
// address: 0x49eccc
// body: available
// range: 0x49eccc-0x49ee27 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::filebuf::_M_terminate_output() */

bool __thiscall std::filebuf::_M_terminate_output(filebuf *this)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  __basic_file<char> *this_00;
  int iVar5;
  int *in_stack_00000004;
  bool local_a1;
  int local_a0;
  undefined1 local_9c [128];
  undefined1 local_1c [12];
  
  local_a1 = true;
  if ((uint)in_stack_00000004[4] < (uint)in_stack_00000004[5]) {
    iVar5 = (**(code **)(*in_stack_00000004 + 0x34))();
    local_a1 = iVar5 != -1;
  }
  if (*(char *)((int)in_stack_00000004 + 0x4a) != '\0') {
    piVar1 = (int *)in_stack_00000004[0x16];
    if (piVar1 == (int *)0x0) {
      __throw_bad_cast();
    }
    cVar2 = (**(code **)(*piVar1 + 0x18))(piVar1);
    if ((cVar2 == '\0') && (local_a1 != false)) {
      iVar5 = 0;
      do {
        uVar4 = (**(code **)(*(int *)in_stack_00000004[0x16] + 0xc))
                          ((int *)in_stack_00000004[0x16],in_stack_00000004 + 0xe,local_9c,local_1c,
                           &local_a0);
        if (uVar4 == 2) {
          local_a1 = false;
        }
        else if (uVar4 < 2) {
          iVar5 = local_a0 - (int)local_9c;
          if (0 < iVar5) {
            iVar3 = __basic_file<char>::xsputn
                              (this_00,(char *)(in_stack_00000004 + 10),(int)local_9c);
            local_a1 = (bool)(local_a1 & -(iVar3 == iVar5));
          }
        }
        if (iVar5 < 1 || uVar4 != 1) {
          if (local_a1 == false) {
            return false;
          }
          iVar5 = (**(code **)(*in_stack_00000004 + 0x34))();
          return (bool)(local_a1 & -(iVar5 != -1));
        }
      } while (local_a1 != false);
    }
  }
  return local_a1;
}

