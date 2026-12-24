/* Ghidra pseudocode, not original source. Address: 10009ad7 */


/* Library Function - Single Match
    __initialize_onexit_table
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

undefined4 __cdecl __initialize_onexit_table(int *param_1)

{
  int iVar1;
  
  iVar1 = DAT_1001e040;
  if (param_1 == (int *)0x0) {
    return 0xffffffff;
  }
  if (*param_1 == param_1[2]) {
    *param_1 = DAT_1001e040;
    param_1[1] = iVar1;
    param_1[2] = iVar1;
  }
  return 0;
}

