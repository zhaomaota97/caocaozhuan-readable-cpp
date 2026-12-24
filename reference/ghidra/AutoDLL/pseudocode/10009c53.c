/* Ghidra pseudocode, not original source. Address: 10009c53 */


/* Library Function - Single Match
    ___acrt_uninitialize_critical
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

undefined4 ___acrt_uninitialize_critical(void)

{
  undefined4 uVar1;
  
  uVar1 = ___acrt_uninitialize_ptd();
  return CONCAT31((int3)((uint)uVar1 >> 8),1);
}

