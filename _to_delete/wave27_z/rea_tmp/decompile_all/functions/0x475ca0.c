// rea decompile_all
// name: std::locale::name
// address: 0x475ca0
// body: available
// range: 0x475ca0-0x475d78 inclusive
// range: 0x475d80-0x475f70 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::locale::name() const */

string * std::locale::name(void)

{
  int iVar1;
  string *this;
  string *this_00;
  string *extraout_ECX;
  string *psVar2;
  string *this_01;
  string *this_02;
  string *in_stack_00000004;
  int *in_stack_00000008;
  uint uVar3;
  char *pcVar4;
  undefined *puVar5;
  uint local_78;
  uint local_6c;
  
  __Unwind_SjLj_Register();
  local_6c = 0;
  *(undefined **)in_stack_00000004 = &DAT_004bd51c;
  do {
    iVar1 = strcmp();
    local_6c = local_6c + 1;
    if (iVar1 != 0) break;
  } while (local_6c < 5);
  if (iVar1 != 0) {
    pcVar4 = "LC_CTYPE";
    strlen();
    std::string::append(this,(char *)in_stack_00000004,(uint)pcVar4);
    uVar3 = *(uint *)(*(int *)in_stack_00000004 + -0xc);
    if (uVar3 == 0x3ffffffc) {
      __throw_length_error("basic_string::_M_replace_aux");
    }
    std::string::_M_mutate((string *)0x0,(uint)in_stack_00000004,uVar3,0);
    *(undefined1 *)(*(int *)in_stack_00000004 + uVar3) = 0x3d;
    uVar3 = **(uint **)(*in_stack_00000008 + 0x10);
    strlen();
    std::string::append(this_00,(char *)in_stack_00000004,uVar3);
    local_78 = 1;
    do {
      uVar3 = *(uint *)(*(int *)in_stack_00000004 + -0xc);
      psVar2 = in_stack_00000004;
      if (uVar3 == 0x3ffffffc) {
        __throw_length_error("basic_string::_M_replace_aux");
        psVar2 = extraout_ECX;
      }
      std::string::_M_mutate(psVar2,(uint)in_stack_00000004,uVar3,0);
      *(undefined1 *)(*(int *)in_stack_00000004 + uVar3) = 0x3b;
      puVar5 = (&__gnu_cxx::category_names)[local_78];
      strlen();
      std::string::append(this_01,(char *)in_stack_00000004,(uint)puVar5);
      psVar2 = *(string **)(*(int *)in_stack_00000004 + -0xc);
      if (psVar2 == (string *)0x3ffffffc) {
        __throw_length_error("basic_string::_M_replace_aux");
      }
      std::string::_M_mutate(psVar2,(uint)in_stack_00000004,(uint)psVar2,0);
      psVar2[*(int *)in_stack_00000004] = (string)0x3d;
      uVar3 = *(uint *)(*(int *)(*in_stack_00000008 + 0x10) + local_78 * 4);
      strlen();
      std::string::append(this_02,(char *)in_stack_00000004,uVar3);
      local_78 = local_78 + 1;
    } while (local_78 < 6);
  }
  else {
    uVar3 = **(uint **)(*in_stack_00000008 + 0x10);
    strlen();
    std::string::assign(in_stack_00000004,(char *)in_stack_00000004,uVar3);
  }
  __Unwind_SjLj_Unregister();
  return in_stack_00000004;
}

