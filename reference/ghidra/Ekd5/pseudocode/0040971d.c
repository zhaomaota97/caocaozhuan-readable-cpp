/* Ghidra pseudocode, not original source. Address: 0040971d */

bool __thiscall FUN_0040971d(void *this,HMODULE param_1,uint param_2)

{
  HRSRC hResInfo;
  HGLOBAL hResData;
  LPVOID pvVar1;
  uint uVar2;
  
  FUN_00409caa(this);
  hResInfo = FindResourceA(param_1,(LPCSTR)(param_2 & 0xffff),(LPCSTR)0x2);
  hResData = LoadResource(param_1,hResInfo);
  if (hResData != (HGLOBAL)0x0) {
    pvVar1 = LockResource(hResData);
    *(LPVOID *)this = pvVar1;
    *(undefined4 *)((int)this + 4) = *(undefined4 *)this;
    uVar2 = FUN_00409eec(this);
    *(uint *)((int)this + 4) = *(int *)((int)this + 4) + 0x28 + (uVar2 & 0xffff) * 4;
  }
  return hResData != (HGLOBAL)0x0;
}

