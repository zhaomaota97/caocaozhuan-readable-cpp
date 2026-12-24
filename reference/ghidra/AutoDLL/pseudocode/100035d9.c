/* Ghidra pseudocode, not original source. Address: 100035d9 */


/* Library Function - Single Match
    ___scrt_dllmain_crt_thread_attach
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

undefined1 ___scrt_dllmain_crt_thread_attach(void)

{
  bool bVar1;
  
  bVar1 = ___vcrt_thread_attach();
  if (bVar1) {
    bVar1 = FUN_10009c10();
    if (bVar1) {
      return 1;
    }
    FUN_10004597();
  }
  return 0;
}

