// rea decompile_all
// name: get_ttype_entry
// address: 0x46eef0
// body: available
// range: 0x46eef0-0x46ef62 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x46ef1e to 0x47c740 abort (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* get_ttype_entry(lsda_header_info*, unsigned int) */

undefined4 __fastcall get_ttype_entry(lsda_header_info *param_1,uint param_2)

{
  byte bVar1;
  int in_EAX;
  byte bVar2;
  char cVar3;
  uint *in_stack_ffffffe8;
  undefined4 local_10;
  
  cVar3 = '\0';
  bVar1 = *(byte *)(in_EAX + 0x14);
  if (bVar1 != 0xff) {
    cVar3 = '\x02';
    bVar2 = bVar1 & 7;
    if (bVar2 != 2) {
      if (bVar2 < 3) {
        cVar3 = '\x04';
        if ((bVar1 & 7) != 0) {
LAB_0046ef1e:
                    /* WARNING: Subroutine does not return */
          abort();
        }
      }
      else {
        cVar3 = '\x04';
        if (bVar2 != 3) {
          if (bVar2 != 4) goto LAB_0046ef1e;
          cVar3 = '\b';
        }
      }
    }
  }
  read_encoded_value_with_base
            ((char)*(undefined4 *)(in_EAX + 0xc) - (char)param_2 * cVar3,*(uint *)(in_EAX + 8),
             (uchar *)&local_10,in_stack_ffffffe8);
  return local_10;
}

