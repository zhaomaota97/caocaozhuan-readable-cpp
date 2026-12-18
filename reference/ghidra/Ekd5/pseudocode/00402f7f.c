/* Ghidra pseudocode, not original source. Address: 00402f7f */

undefined4 __thiscall FUN_00402f7f(void *this,uint *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  HANDLE pvVar2;
  undefined4 uVar3;
  DWORD local_8;
  
  FUN_004025ae(this,1);
  *(undefined4 *)((int)this + 0x10) = param_2;
  *(undefined4 *)((int)this + 0x14) = param_3;
  FUN_004192c5((int *)((int)this + 8));
  iVar1 = FUN_00418f5c((void *)((int)this + 8),param_1,0);
  if (iVar1 == 0) {
    uVar3 = 0;
  }
  else {
    FUN_004036a0(this,1);
    pvVar2 = CreateThread((LPSECURITY_ATTRIBUTES)0x0,0,FUN_00402574,this,0,&local_8);
    *(HANDLE *)((int)this + 4) = pvVar2;
    if (*(int *)((int)this + 4) != 0) {
      SetThreadPriority(*(HANDLE *)((int)this + 4),2);
    }
    uVar3 = 1;
  }
  return uVar3;
}

