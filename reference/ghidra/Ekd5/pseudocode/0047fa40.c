/* Ghidra pseudocode, not original source. Address: 0047fa40 */

int __thiscall FUN_0047fa40(void *this,uint param_1,int param_2,int param_3)

{
  char cVar1;
  int iVar2;
  
  if (*(uint *)((int)this + 4) < param_1) {
    param_1 = *(uint *)((int)this + 4);
  }
  cVar1 = *(char *)((int)this + 0x10);
  if (cVar1 != '\x01') {
    if (cVar1 == '\x02') {
      iVar2 = FUN_0047f9e2(param_1,param_2,param_3);
      return iVar2;
    }
    if (cVar1 != '\x04') {
      return 0;
    }
  }
  return *(int *)((int)this + 0xc) + param_1;
}

