// rea decompile_all
// name: std::money_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>>::do_put
// address: 0x490c5c
// body: available
// range: 0x490c5c-0x490f18 inclusive
// range: 0x490f80-0x490fc7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::money_put<char, std::ostreambuf_iterator<char, std::char_traits<char> >
   >::do_put(std::ostreambuf_iterator<char, std::char_traits<char> >, bool, std::ios_base&, char,
   long double) const */

undefined8 __cdecl
std::money_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>>::do_put(void)

{
  ctype *pcVar1;
  locale *this;
  ctype<char> *this_00;
  string *this_01;
  string *extraout_ECX;
  string *this_02;
  locale *this_03;
  string *extraout_ECX_00;
  undefined8 uVar2;
  char in_stack_00000010;
  float10 in_stack_0000001c;
  undefined1 auStackY_17c [128];
  locale *_Size;
  allocator *_Size_00;
  undefined4 uVar3;
  int in_stack_ffffff20;
  allocator aaStack_da [18];
  allocator *local_c8;
  allocator *local_c4;
  undefined4 local_98;
  undefined4 local_94 [2];
  undefined4 local_8c;
  code *local_78;
  undefined *local_74;
  undefined1 *local_70;
  undefined *local_6c;
  undefined1 *local_68;
  char local_4c [32];
  locale local_2c [16];
  undefined1 local_1c [12];
  
  local_68 = auStackY_17c + 0x80;
  local_78 = ___gxx_personality_sj0;
  local_74 = &DAT_004b987d;
  local_6c = &DAT_00490f1c;
  local_70 = local_1c;
  __Unwind_SjLj_Register();
  locale::locale(this,local_2c);
  _Size = local_2c;
  local_8c = 3;
  pcVar1 = use_facet<std::ctype<char>>(_Size);
  __alloca((size_t)_Size);
  _Size_00 = aaStack_da + -6;
  local_94[0] = locale::facet::_S_get_c_locale();
  uVar3 = (undefined4)((ulonglong)(double)in_stack_0000001c >> 0x20);
  local_c8 = (allocator *)
             __convert_from_v<double>
                       ((char *)_Size_00,0x40,"%.0f",(double)CONCAT44(local_94,uVar3),(int **)0x0,
                        in_stack_ffffff20);
  if (0x3f < (int)local_c8) {
    __alloca((size_t)_Size_00);
    _Size_00 = aaStack_da + -6;
    local_98 = locale::facet::_S_get_c_locale();
    local_c8 = (allocator *)
               __convert_from_v<double>
                         ((char *)_Size_00,(int)(local_c8 + 1),"%.*f",
                          (double)CONCAT44(&local_98,uVar3),(int **)0x0,in_stack_ffffff20);
  }
  local_c4 = aaStack_da + -6;
  __alloca((size_t)_Size_00);
  local_8c = 3;
  ctype<char>::widen(this_00,(char *)pcVar1,(char *)local_c4,(char *)(local_c4 + (int)local_c8));
  local_8c = 2;
  std::string::string(this_01,local_4c,(uint)(aaStack_da + -6),local_c8);
  if (in_stack_00000010 == '\0') {
    local_8c = 1;
    uVar2 = _M_insert<false>();
    this_02 = extraout_ECX_00;
  }
  else {
    local_8c = 1;
    uVar2 = _M_insert<true>();
    this_02 = extraout_ECX;
  }
  local_8c = 3;
  std::string::~string(this_02);
  locale::~locale(this_03);
  __Unwind_SjLj_Unregister();
  return uVar2;
}

