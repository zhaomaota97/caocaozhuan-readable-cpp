/* Ghidra pseudocode, not original source. Address: 0041f4bd */

undefined4 __thiscall
FUN_0041f4bd(void *this,HWND param_1,ushort param_2,int param_3,int param_4,int param_5,
            undefined4 param_6,int param_7)

{
  bool bVar1;
  undefined4 uVar2;
  undefined3 extraout_var;
  int iVar3;
  bool bVar4;
  undefined4 local_c;
  
  local_c = 1;
  bVar4 = param_7 != 0;
  if (param_2 < 4) {
    FUN_00475e67(&DAT_004b6a98,0);
    FUN_004759bc(0);
    FUN_0042c557();
    uVar2 = FUN_00418f06((uint *)(&PTR_s_LOGO_AVI_0048b6d8)[param_2]);
    FUN_0047c754(0,0);
    FUN_0041f13b(this,param_1,uVar2);
    if ((*(int *)((int)this + 0x10) != 0) ||
       (bVar1 = FUN_00474c11(&DAT_0048b748), CONCAT31(extraout_var,bVar1) != 0)) {
      DAT_00497a90 = 0;
      DAT_00497a94 = param_4;
      do {
        FUN_0041f3e4(this,(uint)param_1);
        do {
          if (*(int *)((int)this + 0x14) == 0) goto LAB_0041f63a;
          FUN_0047eac4();
          if (bVar4) {
            FUN_0042c646(param_7);
            param_4 = 1;
            bVar4 = false;
            DAT_00497a94 = 1;
          }
          iVar3 = FUN_004263c5(&DAT_00497aa0,DAT_00497a9c);
          if ((iVar3 == 0) && (DAT_00497a90 == 0)) {
            bVar1 = false;
          }
          else {
            bVar1 = true;
          }
        } while ((param_4 == 0) || (!bVar1));
        local_c = 0;
        param_3 = 0;
LAB_0041f63a:
        if (param_3 == 0) {
          if (param_5 == 0) {
            FUN_0041f0cb(this,param_1);
            FUN_0047c754(0,0x100);
            return local_c;
          }
          return local_c;
        }
        mciSendCommandA((uint)DAT_00497ae0,0x807,0x100,0);
      } while( true );
    }
    FUN_0047c754(0,0x100);
  }
  return 0;
}

