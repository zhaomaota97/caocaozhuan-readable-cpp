/* Ghidra pseudocode, not original source. Address: 1000458c */


/* Library Function - Single Match
    ___vcrt_thread_attach
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

bool ___vcrt_thread_attach(void)

{
  LPVOID pvVar1;
  
  pvVar1 = ___vcrt_getptd_noexit();
  return pvVar1 != (LPVOID)0x0;
}

