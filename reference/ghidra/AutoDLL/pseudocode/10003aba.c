/* Ghidra pseudocode, not original source. Address: 10003aba */


/* Library Function - Single Match
    void __cdecl __scrt_throw_std_bad_alloc(void)
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

void __cdecl __scrt_throw_std_bad_alloc(void)

{
  code *pcVar1;
  int local_10 [3];
  
  FUN_100039f3(local_10);
  FUN_100047f6(local_10,&DAT_1001c7ec);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

