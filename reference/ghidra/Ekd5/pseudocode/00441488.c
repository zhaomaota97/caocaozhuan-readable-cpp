/* Ghidra pseudocode, not original source. Address: 00441488 */

void __thiscall FUN_00441488(void *this,char param_1,byte param_2,byte param_3)

{
  bool bVar1;
  char cVar2;
  undefined1 uVar3;
  undefined3 extraout_var;
  undefined4 uVar4;
  undefined2 extraout_var_00;
  undefined4 extraout_ECX;
  undefined2 extraout_var_01;
  int extraout_EDX;
  int extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined8 uVar5;
  byte bVar6;
  byte bVar7;
  int iVar8;
  int local_8;
  
  FUN_0045503f(&DAT_004b4250,*(byte *)((int)this + 6),*(byte *)((int)this + 7));
  FUN_004544d3(&DAT_004b4250,(byte *)((int)this + 6));
  bVar1 = FUN_00425af0(this,4);
  iVar8 = extraout_EDX;
  if (CONCAT31(extraout_var,bVar1) == 0) {
    FUN_0044049e(this);
    iVar8 = extraout_EDX_00;
  }
  local_8 = 0;
  while (local_8 < 2) {
    if (param_1 == '\0') {
      if (0 < local_8) {
        FUN_004350f0(&DAT_004b4250,1);
        uVar5 = FUN_0043f8be(this,extraout_EDX_01);
        if (((uint)uVar5 & 0xff) != 0xff) {
          iVar8 = 0;
          uVar4 = FUN_0043f8be(this,(int)((ulonglong)uVar5 >> 0x20));
          FUN_004539dc(&DAT_004b4250,
                       CONCAT22((short)((uint)uVar4 >> 0x10),*(undefined2 *)((int)this + 6)),
                       (char)uVar4,iVar8);
        }
      }
    }
    else if (param_1 == '\x01') {
      if (local_8 < 1) {
        uVar5 = FUN_0043f8be(this,iVar8);
        if (((uint)uVar5 & 0xff) != 0xff) {
          iVar8 = 0;
          uVar4 = FUN_0043f8be(this,(int)((ulonglong)uVar5 >> 0x20));
          FUN_004539dc(&DAT_004b4250,
                       CONCAT22((short)((uint)uVar4 >> 0x10),*(undefined2 *)((int)this + 6)),
                       (char)uVar4,iVar8);
        }
      }
      else {
        FUN_00453e32(&DAT_004b4250);
        FUN_00454f10(&DAT_004b4250,CONCAT31((int3)((uint)extraout_ECX >> 8),param_2),0);
        FUN_00453a40(&DAT_004b4250,param_2);
        FUN_004404bd(&DAT_004b2c50 + (uint)param_2 * 0x24,'\x01',*(byte *)((int)this + 4),0xff);
      }
    }
    else if (param_1 == '\x02') {
      if (local_8 < 1) {
        cVar2 = FUN_00418c90((int)(&DAT_004af4c0 + (uint)param_3 * 0x46));
        if (cVar2 != -1) {
          iVar8 = 0;
          uVar3 = FUN_00418c90((int)(&DAT_004af4c0 + (uint)param_3 * 0x46));
          FUN_004539dc(&DAT_004b4250,CONCAT22(extraout_var_01,*(undefined2 *)((int)this + 6)),uVar3,
                       iVar8);
        }
      }
      else {
        FUN_00453e32(&DAT_004b4250);
        FUN_00454f10(&DAT_004b4250,CONCAT31((int3)((uint)extraout_EDX_02 >> 8),param_2),0);
        FUN_00453a40(&DAT_004b4250,param_2);
        bVar6 = *(byte *)((int)this + 4);
        bVar7 = param_3;
        uVar4 = FUN_0044171e(param_3);
        FUN_004404bd(&DAT_004b2c50 + (uint)param_2 * 0x24,(char)uVar4,bVar6,bVar7);
      }
    }
    FUN_00406730(0x4b3d08);
    FUN_00453b13(&DAT_004b4250);
    iVar8 = FUN_0042c56b();
    if (iVar8 != 0) break;
    FUN_0042c646(4);
    iVar8 = local_8 + 1;
    local_8 = iVar8;
  }
  FUN_0045461c(&DAT_004b4250);
  FUN_00453e32(&DAT_004b4250);
  FUN_004350f0(&DAT_004b4250,0);
  FUN_004539dc(&DAT_004b4250,CONCAT22(extraout_var_00,*(undefined2 *)((int)this + 6)),0xff,0);
  FUN_00453b13(&DAT_004b4250);
  return;
}

