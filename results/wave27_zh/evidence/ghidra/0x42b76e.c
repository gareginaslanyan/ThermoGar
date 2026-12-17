
int __cdecl _main(int _Argc,char **_Argv,char **_Env)

{
  char cVar1;
  int iVar2;
  int iVar3;
  ostream *poVar4;
  _func_ostream_ptr_ostream_ptr *p_Var5;
  ostream *this;
  ostream *this_00;
  size_t in_stack_ffffffd0;
  
  __alloca(in_stack_ffffffd0);
  ___main();
  cVar1 = hp(_Argv[1]);
  if (cVar1 == '\0') {
                    /* WARNING: Subroutine does not return */
    exit(1);
  }
  if (_Argc < 3) {
    _pathToTemp = "";
  }
  else {
    _pathToTemp = _Argv[2];
  }
  iVar2 = clock();
  readIn(_pathToTemp);
  getYS(_pathToTemp);
  calcTemper(_pathToTemp);
  iVar3 = clock();
  poVar4 = std::operator<<((ostream *)&std::cout,"Total CPU time for CCT calculation is ");
  p_Var5 = (_func_ostream_ptr_ostream_ptr *)
           std::ostream::operator<<
                     (this,(double)CONCAT44(SUB84((double)iVar3 / 1000.0 - (double)iVar2 / 1000.0,0)
                                            ,poVar4));
  std::ostream::operator<<(this_00,p_Var5);
  return 0;
}

