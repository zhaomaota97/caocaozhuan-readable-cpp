/* Ghidra pseudocode, not original source. Address: 004061fc */

void __thiscall FUN_004061fc(void *this,byte param_1,byte param_2)

{
  undefined1 uVar1;
  bool bVar2;
  undefined4 uVar3;
  undefined1 *puVar4;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  *(byte *)this = param_1;
  *(byte *)((int)this + 1) = param_2;
  *(undefined **)((int)this + 0xc) = &DAT_004b2c50 + (uint)param_1 * 0x24;
  uVar3 = FUN_0045f670(*(undefined4 **)((int)this + 0xc));
  *(undefined4 *)((int)this + 4) = uVar3;
  *(undefined **)((int)this + 8) = &DAT_004a1b68 + *(int *)((int)this + 4) * 0x48;
  puVar4 = (undefined1 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 1) * 0x24));
  FUN_004065a0((void *)((int)this + 0x425),puVar4);
  uVar1 = FUN_00407818(*(void **)((int)this + 8));
  *(undefined1 *)((int)this + 0x424) = uVar1;
  FUN_0047fd13((undefined4 *)((int)this + 0x10),0x74,0xff);
  FUN_0047fd13((undefined4 *)((int)this + 0x84),0x74,0);
  FUN_0047fd13((undefined4 *)((int)this + 0x254),0x74,0);
  *(undefined1 *)((int)this + 0x10) = *(undefined1 *)((int)this + 1);
  FUN_0043652e(*(void **)((int)this + 0xc),
               CONCAT31((int3)((uint)this >> 8),*(undefined1 *)((int)this + 1)),
               *(undefined1 *)((int)this + 0x424),(byte *)((int)this + 0x11),0,0xff,0xff);
  *(undefined4 *)((int)this + 0x428) = 0;
  *(undefined4 *)((int)this + 0x42c) = 0;
  FUN_0047fd13((undefined4 *)((int)this + 0x430),0x74,0);
  bVar2 = FUN_0043ff54(*(int *)((int)this + 0xc));
  *(uint *)((int)this + 0x600) = CONCAT31(extraout_var,bVar2);
  *(undefined4 *)((int)this + 0x604) = 0;
  *(undefined4 *)((int)this + 0x60c) = 0;
  *(undefined4 *)((int)this + 0x610) = 0;
  bVar2 = FUN_00406710(*(int *)((int)this + 0xc));
  if (CONCAT31(extraout_var_00,bVar2) != 0) {
    FUN_0044f960(&DAT_004b5df0,*(undefined4 *)((int)this + 4));
  }
  return;
}

