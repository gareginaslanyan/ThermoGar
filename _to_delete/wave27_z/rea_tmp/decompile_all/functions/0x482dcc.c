// rea decompile_all
// name: std::num_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::_M_extract_int<unsigned_int>
// address: 0x482dcc
// body: available
// range: 0x482dcc-0x483661 inclusive
// range: 0x483695-0x4839aa inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0048329e) */
/* WARNING: Removing unreachable block (ram,0x004832a5) */
/* WARNING: Removing unreachable block (ram,0x00483149) */
/* WARNING: Removing unreachable block (ram,0x00483155) */
/* WARNING: Removing unreachable block (ram,0x0048315d) */
/* WARNING: Removing unreachable block (ram,0x0048391c) */
/* WARNING: Removing unreachable block (ram,0x00483169) */
/* WARNING: Removing unreachable block (ram,0x0048316c) */
/* WARNING: Removing unreachable block (ram,0x00483171) */
/* WARNING: Removing unreachable block (ram,0x00483178) */
/* WARNING: Removing unreachable block (ram,0x00483196) */
/* WARNING: Removing unreachable block (ram,0x0048319e) */
/* WARNING: Removing unreachable block (ram,0x00483906) */
/* WARNING: Removing unreachable block (ram,0x004831aa) */
/* WARNING: Removing unreachable block (ram,0x004831ad) */
/* WARNING: Removing unreachable block (ram,0x004831b2) */
/* WARNING: Removing unreachable block (ram,0x004831be) */
/* WARNING: Removing unreachable block (ram,0x0048346e) */
/* WARNING: Removing unreachable block (ram,0x004831d1) */
/* WARNING: Removing unreachable block (ram,0x00483476) */
/* WARNING: Removing unreachable block (ram,0x004831d9) */
/* WARNING: Removing unreachable block (ram,0x004831e1) */
/* WARNING: Removing unreachable block (ram,0x004831f6) */
/* WARNING: Removing unreachable block (ram,0x004831fe) */
/* WARNING: Removing unreachable block (ram,0x004838f0) */
/* WARNING: Removing unreachable block (ram,0x0048320a) */
/* WARNING: Removing unreachable block (ram,0x0048320d) */
/* WARNING: Removing unreachable block (ram,0x00483212) */
/* WARNING: Removing unreachable block (ram,0x0048321e) */
/* WARNING: Removing unreachable block (ram,0x00483254) */
/* WARNING: Removing unreachable block (ram,0x00483264) */
/* WARNING: Removing unreachable block (ram,0x00483277) */
/* WARNING: Removing unreachable block (ram,0x0048327f) */
/* WARNING: Removing unreachable block (ram,0x0048328e) */
/* WARNING: Removing unreachable block (ram,0x00483291) */
/* WARNING: Removing unreachable block (ram,0x004834bf) */
/* WARNING: Removing unreachable block (ram,0x004834e3) */
/* WARNING: Removing unreachable block (ram,0x004834ec) */
/* WARNING: Removing unreachable block (ram,0x004835a5) */
/* WARNING: Removing unreachable block (ram,0x00483974) */
/* WARNING: Removing unreachable block (ram,0x004835b3) */
/* WARNING: Removing unreachable block (ram,0x004835d1) */
/* WARNING: Removing unreachable block (ram,0x004835e4) */
/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* std::istreambuf_iterator<char, std::char_traits<char> > std::num_get<char,
   std::istreambuf_iterator<char, std::char_traits<char> > >::_M_extract_int<unsigned
   int>(std::istreambuf_iterator<char, std::char_traits<char> >, std::istreambuf_iterator<char,
   std::char_traits<char> >, std::ios_base&, std::_Ios_Iostate&, unsigned int&) const */

undefined8 __cdecl
std::num_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::
_M_extract_int<unsigned_int>
          (undefined4 param_1,int *param_2,uint param_3,int *param_4,uint param_5,int param_6,
          uint *param_7,undefined4 *param_8)

{
  bool bVar1;
  bool bVar2;
  int *piVar3;
  uint *puVar4;
  string sVar5;
  char cVar6;
  string *this;
  string *psVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  istreambuf_iterator<char,std::char_traits<char>> *piVar11;
  int iVar12;
  istreambuf_iterator<char,std::char_traits<char>> *piVar13;
  __use_cache<std::__numpunct_cache<char>> *this_00;
  undefined4 *puVar14;
  istreambuf_iterator<char,std::char_traits<char>> *this_01;
  string *extraout_ECX;
  istreambuf_iterator<char,std::char_traits<char>> *extraout_ECX_00;
  string *extraout_ECX_01;
  string *extraout_ECX_02;
  undefined4 *extraout_ECX_03;
  string *extraout_ECX_04;
  undefined1 auStackY_18c [128];
  istreambuf_iterator<char,std::char_traits<char>> *local_a0;
  bool local_99;
  string *local_98;
  istreambuf_iterator<char,std::char_traits<char>> *local_7c;
  locale local_61 [5];
  undefined4 local_5c;
  code *local_48;
  undefined *local_44;
  undefined1 *local_40;
  undefined *local_3c;
  undefined1 *local_38;
  int local_2c [4];
  undefined1 local_1c [12];
  
  puVar4 = param_7;
  iVar12 = param_6;
  local_40 = local_1c;
  local_38 = auStackY_18c + 0x80;
  local_48 = ___gxx_personality_sj0;
  local_44 = &DAT_004b97c9;
  local_3c = &DAT_00483662;
  __Unwind_SjLj_Register();
  local_5c = 0xffffffff;
  this = (string *)__use_cache<std::__numpunct_cache<char>>::operator()(this_00,local_61);
  psVar7 = this + 0x4a;
  local_7c = (istreambuf_iterator<char,std::char_traits<char>> *)0x8;
  uVar8 = *(uint *)(iVar12 + 0xc) & 0x4a;
  if (uVar8 != 0x40) {
    local_7c = (istreambuf_iterator<char,std::char_traits<char>> *)
               (((uVar8 == 8) - 1 & 0xfffffffa) + 0x10);
  }
  bVar2 = false;
  uVar9 = 0xffffffff;
  if ((param_2 != (int *)0x0) && (uVar9 = param_3, param_3 == 0xffffffff)) {
    if ((byte *)param_2[2] < (byte *)param_2[3]) {
      uVar9 = (uint)*(byte *)param_2[2];
    }
    else {
      local_5c = 0xffffffff;
      uVar9 = (**(code **)(*param_2 + 0x24))();
    }
    if (uVar9 == 0xffffffff) {
      param_2 = (int *)0x0;
    }
  }
  uVar10 = 0xffffffff;
  if ((param_4 != (int *)0x0) && (uVar10 = param_5, param_5 == 0xffffffff)) {
    if ((byte *)param_4[2] < (byte *)param_4[3]) {
      uVar10 = (uint)*(byte *)param_4[2];
    }
    else {
      local_5c = 0xffffffff;
      uVar10 = (**(code **)(*param_4 + 0x24))();
    }
    if (uVar10 == 0xffffffff) {
      param_4 = (int *)0x0;
    }
  }
  bVar1 = false;
  if (uVar9 == 0xffffffff) {
    if (uVar10 != 0xffffffff) goto LAB_00482edd;
  }
  else if (uVar10 == 0xffffffff) goto LAB_00482edd;
  bVar1 = true;
LAB_00482edd:
  if (!bVar1) {
    uVar9 = 0xffffffff;
    if ((param_2 != (int *)0x0) && (uVar9 = param_3, param_3 == 0xffffffff)) {
      if ((byte *)param_2[2] < (byte *)param_2[3]) {
        uVar9 = (uint)*(byte *)param_2[2];
      }
      else {
        local_5c = 0xffffffff;
        uVar9 = (**(code **)(*param_2 + 0x24))();
      }
      if (uVar9 == 0xffffffff) {
        param_2 = (int *)0x0;
      }
    }
    sVar5 = SUB41(uVar9,0);
    if ((this[0x4b] == sVar5) &&
       (((this[0x10] == (string)0x0 || (this[0x25] != sVar5)) && (this[0x24] != sVar5))))
    goto LAB_0048305a;
  }
  do {
    uVar9 = 0xffffffff;
    if ((param_2 != (int *)0x0) && (uVar9 = param_3, param_3 == 0xffffffff)) {
      if ((byte *)param_2[2] < (byte *)param_2[3]) {
        uVar9 = (uint)*(byte *)param_2[2];
      }
      else {
        local_5c = 0xffffffff;
        uVar9 = (**(code **)(*param_2 + 0x24))();
      }
      if (uVar9 == 0xffffffff) {
        param_2 = (int *)0x0;
      }
    }
    psVar7 = (string *)&param_4;
    uVar10 = 0xffffffff;
    if ((param_4 != (int *)0x0) && (uVar10 = param_5, param_5 == 0xffffffff)) {
      if ((byte *)param_4[2] < (byte *)param_4[3]) {
        uVar10 = (uint)*(byte *)param_4[2];
      }
      else {
        local_5c = 0xffffffff;
        uVar10 = (**(code **)(*param_4 + 0x24))();
        psVar7 = extraout_ECX_02;
      }
      if (uVar10 == 0xffffffff) {
        param_4 = (int *)0x0;
      }
    }
    bVar1 = false;
    if (uVar9 == 0xffffffff) {
      if (uVar10 == 0xffffffff) {
LAB_004830aa:
        bVar1 = true;
      }
    }
    else if (uVar10 != 0xffffffff) goto LAB_004830aa;
    if (bVar1) goto LAB_004830fd;
    puVar14 = &param_2;
    uVar9 = 0xffffffff;
    if ((param_2 != (int *)0x0) && (uVar9 = param_3, param_3 == 0xffffffff)) {
      if ((byte *)param_2[2] < (byte *)param_2[3]) {
        uVar9 = (uint)*(byte *)param_2[2];
      }
      else {
        local_5c = 0xffffffff;
        uVar9 = (**(code **)(*param_2 + 0x24))();
        puVar14 = extraout_ECX_03;
      }
      if (uVar9 == 0xffffffff) {
        param_2 = (int *)0x0;
      }
    }
    sVar5 = SUB41(uVar9,0);
    psVar7 = (string *)CONCAT31((int3)((uint)puVar14 >> 8),sVar5);
    if (((this[0x10] != (string)0x0) && (this[0x25] == sVar5)) || (this[0x24] == sVar5))
    goto LAB_004830fd;
    if ((sVar5 != this[0x4e]) ||
       ((bVar2 && (local_7c != (istreambuf_iterator<char,std::char_traits<char>> *)0xa)))) break;
    bVar2 = true;
LAB_0048305a:
    local_5c = 0xffffffff;
    istreambuf_iterator<char,std::char_traits<char>>::operator++
              ((istreambuf_iterator<char,std::char_traits<char>> *)psVar7);
  } while( true );
  if (bVar2) {
    if ((this[0x4c] == sVar5) || (sVar5 == this[0x4d])) {
      if (uVar8 == 0) {
        local_7c = (istreambuf_iterator<char,std::char_traits<char>> *)0x10;
      }
      if (local_7c == (istreambuf_iterator<char,std::char_traits<char>> *)0x10) {
        bVar2 = false;
        local_5c = 0xffffffff;
        istreambuf_iterator<char,std::char_traits<char>>::operator++
                  ((istreambuf_iterator<char,std::char_traits<char>> *)psVar7);
        psVar7 = extraout_ECX_01;
      }
    }
    else if (uVar8 == 0) {
      local_7c = (istreambuf_iterator<char,std::char_traits<char>> *)0x8;
    }
  }
LAB_004830fd:
  local_5c = 0xffffffff;
  std::string::string(psVar7);
  if (this[0x10] != (string)0x0) {
    local_5c = 1;
    std::string::reserve(this,(uint)local_2c);
  }
  local_99 = false;
  local_98 = (string *)0x0;
  local_a0 = (istreambuf_iterator<char,std::char_traits<char>> *)0x0;
  piVar11 = (istreambuf_iterator<char,std::char_traits<char>> *)(0xffffffff / ZEXT48(local_7c));
  do {
    uVar8 = 0xffffffff;
    if ((param_2 != (int *)0x0) && (uVar8 = param_3, param_3 == 0xffffffff)) {
      if ((byte *)param_2[2] < (byte *)param_2[3]) {
        uVar8 = (uint)*(byte *)param_2[2];
      }
      else {
        local_5c = 1;
        uVar8 = (**(code **)(*param_2 + 0x24))();
      }
      if (uVar8 == 0xffffffff) {
        param_2 = (int *)0x0;
      }
    }
    uVar9 = 0xffffffff;
    if ((param_4 != (int *)0x0) && (uVar9 = param_5, param_5 == 0xffffffff)) {
      if ((byte *)param_4[2] < (byte *)param_4[3]) {
        uVar9 = (uint)*(byte *)param_4[2];
      }
      else {
        local_5c = 1;
        uVar9 = (**(code **)(*param_4 + 0x24))();
      }
      if (uVar9 == 0xffffffff) {
        param_4 = (int *)0x0;
      }
    }
    bVar1 = false;
    if (uVar8 == 0xffffffff) {
      if (uVar9 == 0xffffffff) {
LAB_00483464:
        bVar1 = true;
      }
    }
    else if (uVar9 != 0xffffffff) goto LAB_00483464;
    if (bVar1) goto LAB_0048369b;
    uVar8 = 0xffffffff;
    if ((param_2 != (int *)0x0) && (uVar8 = param_3, param_3 == 0xffffffff)) {
      if ((byte *)param_2[2] < (byte *)param_2[3]) {
        uVar8 = (uint)*(byte *)param_2[2];
      }
      else {
        local_5c = 1;
        uVar8 = (**(code **)(*param_2 + 0x24))();
      }
      if (uVar8 == 0xffffffff) {
        param_2 = (int *)0x0;
      }
    }
    iVar12 = memchr();
    if ((this[0x10] == (string)0x0) || (SUB41(uVar8,0) != this[0x25])) {
      if ((this[0x24] == SUB41(uVar8,0)) || (iVar12 == 0)) goto LAB_0048369b;
      iVar12 = iVar12 - (int)(this + 0x4e);
      if (0xf < iVar12) {
        iVar12 = iVar12 + -6;
      }
      if (piVar11 < local_a0) {
        local_99 = true;
        this_01 = piVar11;
      }
      else {
        piVar13 = (istreambuf_iterator<char,std::char_traits<char>> *)
                  ((int)local_a0 * (int)local_7c + iVar12);
        local_99 = piVar13 < local_a0 || local_99;
        local_98 = local_98 + 1;
        bVar2 = true;
        this_01 = local_7c;
        local_a0 = piVar13;
      }
    }
    else {
      if (local_98 == (string *)0x0) break;
      uVar8 = *(uint *)(local_2c[0] + -0xc);
      psVar7 = local_98;
      if (uVar8 == 0x3ffffffc) {
        local_5c = 1;
        __throw_length_error("basic_string::_M_replace_aux");
        psVar7 = extraout_ECX;
      }
      local_5c = 1;
      std::string::_M_mutate(psVar7,(uint)local_2c,uVar8,0);
      *(undefined1 *)(local_2c[0] + uVar8) = local_98._0_1_;
      local_98 = (string *)0x0;
      this_01 = extraout_ECX_00;
    }
    local_5c = 1;
    istreambuf_iterator<char,std::char_traits<char>>::operator++(this_01);
  } while( true );
  *puVar4 = *puVar4 | 4;
LAB_0048369b:
  if ((this[0x10] != (string)0x0) && (uVar8 = *(uint *)(local_2c[0] + -0xc), uVar8 != 0)) {
    if (uVar8 == 0x3ffffffc) {
      local_5c = 1;
      __throw_length_error("basic_string::_M_replace_aux");
    }
    local_5c = 1;
    psVar7 = (string *)0x0;
    uVar9 = uVar8;
    std::string::_M_mutate((string *)local_2c,(uint)local_2c,uVar8,0);
    *(undefined1 *)(local_2c[0] + uVar8) = local_98._0_1_;
    cVar6 = std::__verify_grouping((char *)local_2c,uVar9,psVar7);
    if (cVar6 == '\0') {
      *puVar4 = *puVar4 | 4;
    }
  }
  if ((((*puVar4 & 4) != 0) || (local_99)) || (!bVar2)) {
    *puVar4 = *puVar4 | 4;
  }
  else {
    *param_8 = local_a0;
  }
  uVar8 = 0xffffffff;
  if ((param_2 != (int *)0x0) && (uVar8 = param_3, param_3 == 0xffffffff)) {
    if ((byte *)param_2[2] < (byte *)param_2[3]) {
      uVar8 = (uint)*(byte *)param_2[2];
    }
    else {
      local_5c = 1;
      uVar8 = (**(code **)(*param_2 + 0x24))();
    }
    if (uVar8 == 0xffffffff) {
      param_2 = (int *)0x0;
    }
  }
  psVar7 = (string *)&param_4;
  uVar9 = 0xffffffff;
  if ((param_4 != (int *)0x0) && (uVar9 = param_5, param_5 == 0xffffffff)) {
    if ((byte *)param_4[2] < (byte *)param_4[3]) {
      uVar9 = (uint)*(byte *)param_4[2];
    }
    else {
      local_5c = 1;
      uVar9 = (**(code **)(*param_4 + 0x24))();
      psVar7 = extraout_ECX_04;
    }
    if (uVar9 == 0xffffffff) {
      param_4 = (int *)0x0;
    }
  }
  uVar10 = param_3;
  piVar3 = param_2;
  bVar2 = false;
  if (uVar8 == 0xffffffff) {
    if (uVar9 != 0xffffffff) goto LAB_004837ff;
  }
  else if (uVar9 == 0xffffffff) goto LAB_004837ff;
  bVar2 = true;
LAB_004837ff:
  if (bVar2) {
    *puVar4 = *puVar4 | 2;
  }
  local_5c = 0xffffffff;
  std::string::~string(psVar7);
  __Unwind_SjLj_Unregister();
  return CONCAT44(uVar10,piVar3);
}

