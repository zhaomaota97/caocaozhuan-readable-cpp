/* Ghidra pseudocode, not original source. Address: 10009c23 */


/* Library Function - Single Match
    ___acrt_uninitialize
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

undefined1 __cdecl ___acrt_uninitialize(char param_1)

{
  undefined1 uVar1;
  
  if (param_1 != '\0') {
    if (DAT_1001f44c != 0) {
      __flushall();
    }
    return 1;
  }
  uVar1 = ___acrt_execute_uninitializers(0x10017368,0x100173e8);
  return uVar1;
}

