/* Ghidra pseudocode, not original source. Address: 1000a442 */


/* Library Function - Single Match
    ___acrt_uninitialize_ptd
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

undefined4 ___acrt_uninitialize_ptd(void)

{
  int iVar1;
  
  iVar1 = DAT_1001e0d0;
  if (DAT_1001e0d0 != -1) {
    iVar1 = FUN_1000d885();
    DAT_1001e0d0 = -1;
  }
  return CONCAT31((int3)((uint)iVar1 >> 8),1);
}

