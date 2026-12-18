/* Ghidra pseudocode, not original source. Address: 0040d51b */

undefined1 __thiscall FUN_0040d51b(void *this,byte param_1)

{
  char cVar1;
  bool bVar2;
  undefined1 uVar3;
  undefined *puVar4;
  undefined3 extraout_var;
  int iVar5;
  undefined1 local_c;
  
  cVar1 = *(char *)((int)this + (uint)param_1 * 3 + 0x14);
  puVar4 = &DAT_004a1140 + (uint)*(byte *)((int)this + (uint)param_1 * 3 + 0x13) * 0x19;
  local_c = 0xff;
  FUN_0040d4f3(this,param_1);
  bVar2 = FUN_0040c74c((uint)puVar4);
  if (((CONCAT31(extraout_var,bVar2) != 0) && (iVar5 = FUN_0040c76e((uint)puVar4), iVar5 == 0)) &&
     (cVar1 == '\x03')) {
    uVar3 = FUN_00409540((int)puVar4);
    switch(uVar3) {
    case 0:
      local_c = 0x67;
      break;
    case 2:
    case 8:
      local_c = 0x62;
      break;
    case 4:
    case 6:
      local_c = 0x66;
      break;
    case 10:
    case 0xc:
      local_c = 99;
      break;
    case 0xe:
      local_c = 100;
      break;
    case 0x10:
      local_c = 0x65;
    }
  }
  return local_c;
}

