// rea decompile_all
// name: strOnePhaseInfo::strOnePhaseInfo
// address: 0x47c9c0
// body: available
// range: 0x47c9c0-0x47ca47 inclusive
// range: 0x47ca64-0x47ca97 inclusive
// range: 0x47cab4-0x47cae7 inclusive
// range: 0x47cb04-0x47cb37 inclusive
// range: 0x47cb54-0x47cb87 inclusive
// range: 0x47cbf0-0x47cbff inclusive
// range: 0x47cce7-0x47ccfc inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* strOnePhaseInfo::strOnePhaseInfo() */

void __thiscall strOnePhaseInfo::strOnePhaseInfo(strOnePhaseInfo *this)

{
  string *this_00;
  string *this_01;
  vector<std::string,std::allocator<std::string>> *this_02;
  allocator<std::string> *this_03;
  vector<double,std::allocator<double>> *this_04;
  allocator<double> *this_05;
  vector<double,std::allocator<double>> *this_06;
  allocator<double> *this_07;
  vector<std::string,std::allocator<std::string>> *this_08;
  allocator<std::string> *this_09;
  vector<double,std::allocator<double>> *this_10;
  allocator<double> *this_11;
  int in_stack_00000004;
  
  __Unwind_SjLj_Register();
  std::string::string(this_00);
  std::string::string(this_01);
  std::allocator<std::string>::allocator();
  std::vector<std::string,std::allocator<std::string>>::vector
            (this_02,(allocator *)(in_stack_00000004 + 0x10));
  std::allocator<std::string>::~allocator(this_03);
  std::allocator<double>::allocator();
  std::vector<double,std::allocator<double>>::vector
            (this_04,(allocator *)(in_stack_00000004 + 0x1c));
  std::allocator<double>::~allocator(this_05);
  std::allocator<double>::allocator();
  std::vector<double,std::allocator<double>>::vector
            (this_06,(allocator *)(in_stack_00000004 + 0x28));
  std::allocator<double>::~allocator(this_07);
  std::allocator<std::string>::allocator();
  std::vector<std::string,std::allocator<std::string>>::vector
            (this_08,(allocator *)(in_stack_00000004 + 0x4c));
  std::allocator<std::string>::~allocator(this_09);
  std::allocator<double>::allocator();
  std::vector<double,std::allocator<double>>::vector
            (this_10,(allocator *)(in_stack_00000004 + 0x58));
  std::allocator<double>::~allocator(this_11);
  __Unwind_SjLj_Unregister();
  return;
}

