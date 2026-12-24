/* Ghidra pseudocode, not original source. Address: 1000babd */


int __thiscall
FUN_1000babd(void *this,ushort *param_1,undefined4 *param_2,uint param_3,uint *param_4,int param_5)

{
  char cVar1;
  undefined3 extraout_var;
  uint uVar2;
  undefined3 extraout_var_00;
  int iVar3;
  undefined3 extraout_var_01;
  void *pvVar4;
  ushort *puVar5;
  int iVar6;
  byte *pbVar7;
  void *local_c;
  void *pvStack_8;
  
  pbVar7 = (byte *)*param_2;
  local_c = this;
  pvStack_8 = this;
  puVar5 = param_1;
  if (param_1 == (ushort *)0x0) {
    iVar6 = 0;
    cVar1 = FUN_1000ba4e((char *)pbVar7);
    uVar2 = CONCAT31(extraout_var_00,cVar1);
    while (uVar2 = FUN_1000b895((uint *)0x0,pbVar7,uVar2,param_4,param_5), uVar2 != 0xffffffff) {
      if (uVar2 == 0) {
        return iVar6;
      }
      pbVar7 = pbVar7 + uVar2;
      iVar3 = iVar6 + 1;
      if (uVar2 != 4) {
        iVar3 = iVar6;
      }
      iVar6 = iVar3 + 1;
      cVar1 = FUN_1000ba4e((char *)pbVar7);
      uVar2 = CONCAT31(extraout_var_01,cVar1);
    }
    *(undefined1 *)(param_5 + 0x1c) = 1;
    *(undefined4 *)(param_5 + 0x18) = 0x2a;
    iVar6 = -1;
  }
  else {
    for (; param_3 != 0; param_3 = param_3 - 1) {
      cVar1 = FUN_1000ba4e((char *)pbVar7);
      uVar2 = FUN_1000b895((uint *)&local_c,pbVar7,CONCAT31(extraout_var,cVar1),param_4,param_5);
      if (uVar2 == 0xffffffff) {
        *param_2 = pbVar7;
        *(undefined1 *)(param_5 + 0x1c) = 1;
        *(undefined4 *)(param_5 + 0x18) = 0x2a;
        return -1;
      }
      if (uVar2 == 0) {
        pbVar7 = (byte *)0x0;
        *puVar5 = 0;
        break;
      }
      pvVar4 = local_c;
      if ((void *)0xffff < local_c) {
        if (param_3 < 2) break;
        local_c = (void *)((int)local_c + -0x10000);
        param_3 = param_3 - 1;
        *puVar5 = (ushort)((uint)local_c >> 10) | 0xd800;
        puVar5 = puVar5 + 1;
        pvVar4 = (void *)((uint)local_c & 0x3ff | 0xdc00);
      }
      *puVar5 = (ushort)pvVar4;
      pbVar7 = pbVar7 + uVar2;
      puVar5 = puVar5 + 1;
    }
    iVar6 = (int)puVar5 - (int)param_1 >> 1;
    *param_2 = pbVar7;
  }
  return iVar6;
}

