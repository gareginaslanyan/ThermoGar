// rea decompile_all
// name: std::operator<<
// address: 0x4b5cdc
// body: available
// range: 0x4b5cdc-0x4b5ec4 inclusive
// range: 0x4b5ecc-0x4b5f22 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* std::ostream& std::TEMPNAMEPLACEHOLDERVALUE(std::ostream&, char const*) */

ostream * std::operator<<(ostream *param_1,char *param_2)

{
  int *piVar1;
  ostream oVar2;
  char cVar3;
  int iVar4;
  undefined1 auStackY_11c [128];
  char *_Size;
  char acStack_80 [12];
  char *local_74;
  int local_70;
  int local_6c;
  ostream *local_68;
  ostream *local_64;
  undefined4 local_5c;
  code *local_48;
  undefined **local_44;
  undefined1 *local_40;
  undefined *local_3c;
  undefined1 *local_38;
  ostream local_2c [4];
  int *local_28;
  undefined1 local_1c [12];
  
  local_40 = local_1c;
  local_38 = auStackY_11c + 0x80;
  local_48 = ___gxx_personality_sj0;
  local_64 = param_1;
  local_44 = &PTR_DAT_004b8dd4;
  local_3c = &DAT_004b5f23;
  __Unwind_SjLj_Register();
  local_5c = 0xffffffff;
  ostream::sentry::sentry((sentry *)local_64,local_2c);
  if (local_2c[0] == (ostream)0x0) {
    if (param_2 != (char *)0x0) goto LAB_004b5e4c;
  }
  else if (param_2 != (char *)0x0) {
    local_68 = local_64 + *(int *)(*(int *)local_64 + -0xc);
    local_6c = *(int *)(local_68 + 8);
    _Size = param_2;
    local_70 = strlen();
    if (local_70 < local_6c) {
      __alloca((size_t)_Size);
      local_74 = acStack_80;
      if (*(ios *)(local_68 + 0x75) == (ios)0x0) {
        local_5c = 2;
        oVar2 = (ostream)ios::widen((ios *)local_68,(char)local_68);
        local_68[0x74] = oVar2;
        local_68[0x75] = (ostream)0x1;
      }
      local_5c = 2;
      __pad<char,std::char_traits<char>>::_S_pad
                ((ios_base *)(local_64 + *(int *)(*(int *)local_64 + -0xc)),(char)local_68[0x74],
                 local_74,param_2,local_6c,local_70,false);
      local_70 = local_6c;
    }
    local_5c = 2;
    iVar4 = (**(code **)(**(int **)(local_64 + *(int *)(*(int *)local_64 + -0xc) + 0x78) + 0x30))();
    if (iVar4 != local_70) {
      ios::clear();
    }
    *(undefined4 *)(local_64 + *(int *)(*(int *)local_64 + -0xc) + 8) = 0;
    goto LAB_004b5e4c;
  }
  local_5c = 3;
  ios::clear();
LAB_004b5e4c:
  if ((*(byte *)((int)local_28 + *(int *)(*local_28 + -0xc) + 0xd) & 0x20) != 0) {
    cVar3 = uncaught_exception();
    if ((cVar3 == '\0') &&
       (piVar1 = *(int **)((int)local_28 + *(int *)(*local_28 + -0xc) + 0x78), piVar1 != (int *)0x0)
       ) {
      local_5c = 0xffffffff;
      iVar4 = (**(code **)(*piVar1 + 0x18))();
      if (iVar4 == -1) {
        ios::clear();
      }
    }
  }
  __Unwind_SjLj_Unregister();
  return local_64;
}

