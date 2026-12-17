// rea decompile_all
// name: std::fill<__gnu_cxx::__normal_iterator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>*,std::vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>>,std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>
// address: 0x4b4228
// body: available
// range: 0x4b4228-0x4b426e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* void std::fill<__gnu_cxx::__normal_iterator<std::vector<std::vector<std::string,
   std::allocator<std::string > >, std::allocator<std::vector<std::string,
   std::allocator<std::string > > > >*, std::vector<std::vector<std::vector<std::string,
   std::allocator<std::string > >, std::allocator<std::vector<std::string,
   std::allocator<std::string > > > >, std::allocator<std::vector<std::vector<std::string,
   std::allocator<std::string > >, std::allocator<std::vector<std::string,
   std::allocator<std::string > > > > > > >, std::vector<std::vector<std::string,
   std::allocator<std::string > >, std::allocator<std::vector<std::string,
   std::allocator<std::string > > > >
   >(__gnu_cxx::__normal_iterator<std::vector<std::vector<std::string, std::allocator<std::string >
   >, std::allocator<std::vector<std::string, std::allocator<std::string > > > >*,
   std::vector<std::vector<std::vector<std::string, std::allocator<std::string > >,
   std::allocator<std::vector<std::string, std::allocator<std::string > > > >,
   std::allocator<std::vector<std::vector<std::string, std::allocator<std::string > >,
   std::allocator<std::vector<std::string, std::allocator<std::string > > > > > > >,
   __gnu_cxx::__normal_iterator<std::vector<std::vector<std::string, std::allocator<std::string > >,
   std::allocator<std::vector<std::string, std::allocator<std::string > > > >*,
   std::vector<std::vector<std::vector<std::string, std::allocator<std::string > >,
   std::allocator<std::vector<std::string, std::allocator<std::string > > > >,
   std::allocator<std::vector<std::vector<std::string, std::allocator<std::string > >,
   std::allocator<std::vector<std::string, std::allocator<std::string > > > > > > >,
   std::vector<std::vector<std::string, std::allocator<std::string > >,
   std::allocator<std::vector<std::string, std::allocator<std::string > > > > const&) */

void std::
     fill<__gnu_cxx::__normal_iterator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>*,std::vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>>,std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>
               (void)

{
  bool bVar1;
  vector *pvVar2;
  __normal_iterator *in_ECX;
  __normal_iterator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>*,std::vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>>
  *this;
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  *this_00;
  __normal_iterator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>*,std::vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>>
  *this_01;
  __normal_iterator *extraout_ECX;
  __normal_iterator *in_EDX;
  __normal_iterator *extraout_EDX;
  
  while( true ) {
    bVar1 = __gnu_cxx::operator!=(in_ECX,in_EDX);
    if (!bVar1) break;
    pvVar2 = (vector *)
             __gnu_cxx::
             __normal_iterator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>*,std::vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>>
             ::operator*(this);
    vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
    ::operator=(this_00,pvVar2);
    __gnu_cxx::
    __normal_iterator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>*,std::vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>>
    ::operator++(this_01);
    in_ECX = extraout_ECX;
    in_EDX = extraout_EDX;
  }
  return;
}

