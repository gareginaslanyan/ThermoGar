// rea decompile_all
// name: parse_lsda_header
// address: 0x46ee20
// body: available
// range: 0x46ee20-0x46eee3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* parse_lsda_header(_Unwind_Context*, unsigned char const*, lsda_header_info*) */

int __fastcall parse_lsda_header(_Unwind_Context *param_1,uchar *param_2,lsda_header_info *param_3)

{
  _Unwind_Context _Var1;
  _Unwind_Context *in_EAX;
  undefined4 uVar2;
  uint uVar3;
  _Unwind_Context *p_Var4;
  int iVar5;
  _Unwind_Context *extraout_ECX;
  _Unwind_Context *extraout_ECX_00;
  _Unwind_Context *extraout_ECX_01;
  _Unwind_Context *p_Var6;
  uint *in_stack_ffffffd8;
  uint local_14;
  
  uVar2 = 0;
  p_Var6 = param_1;
  if (in_EAX != (_Unwind_Context *)0x0) {
    uVar2 = __Unwind_GetRegionStart();
    p_Var6 = extraout_ECX;
  }
  *(undefined4 *)param_1 = uVar2;
  if (*param_2 == 0xff) {
    *(undefined4 *)(param_1 + 4) = uVar2;
    _Var1 = *(_Unwind_Context *)(param_2 + 1);
    p_Var4 = (_Unwind_Context *)(param_2 + 2);
    param_1[0x14] = _Var1;
  }
  else {
    uVar3 = base_of_encoded_value((uchar)p_Var6,in_EAX);
    p_Var4 = (_Unwind_Context *)
             read_encoded_value_with_base
                       ((uchar)(_Unwind_Context *)(param_2 + 1),uVar3,(uchar *)(param_1 + 4),
                        in_stack_ffffffd8);
    _Var1 = *p_Var4;
    p_Var4 = p_Var4 + 1;
    param_1[0x14] = _Var1;
    p_Var6 = extraout_ECX_00;
  }
  if (_Var1 == (_Unwind_Context)0xff) {
    *(undefined4 *)(param_1 + 0xc) = 0;
  }
  else {
    p_Var4 = (_Unwind_Context *)read_uleb128((uchar *)p_Var6,&local_14);
    *(_Unwind_Context **)(param_1 + 0xc) = p_Var4 + local_14;
    p_Var6 = extraout_ECX_01;
  }
  param_1[0x15] = *p_Var4;
  iVar5 = read_uleb128((uchar *)p_Var6,&local_14);
  *(uint *)(param_1 + 0x10) = iVar5 + local_14;
  return iVar5;
}

