/* Ghidra pseudocode, not original source. Address: 0040b338 */

int __thiscall FUN_0040b338(void *this,uint *param_1,int param_2,int param_3,int param_4)

{
  LPCSTR lpLibFileName;
  HMODULE hLibModule;
  int iVar1;
  
  lpLibFileName = (LPCSTR)FUN_00418ed4(param_1);
  hLibModule = LoadLibraryA(lpLibFileName);
  iVar1 = FUN_0040b19e(this,hLibModule,param_2,param_3,param_4,100);
  *(int *)this = iVar1;
  FreeLibrary(hLibModule);
  return *(int *)this;
}

