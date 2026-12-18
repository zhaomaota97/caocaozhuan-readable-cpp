/* Ghidra pseudocode, not original source. Address: 00474777 */

BOOL __thiscall FUN_00474777(void *this,int param_1,int param_2,int param_3)

{
  ushort uVar1;
  BOOL BVar2;
  uint local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  LPCSTR local_38;
  int local_34;
  uint local_30;
  char local_2c;
  char cStack_2b;
  char cStack_2a;
  char cStack_29;
  char local_28 [4];
  undefined4 local_24;
  undefined4 local_20;
  uint local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined1 local_10;
  undefined4 local_f;
  undefined4 local_b;
  undefined2 local_7;
  undefined1 local_5;
  
  uVar1 = FUN_0042a910((undefined2 *)&DAT_004b0770);
  if ((uVar1 & 0x1000) == 0) {
    BVar2 = 0;
  }
  else if (*(int *)((int)this + 4) == 0) {
    local_1c = 3;
    local_34 = 0;
    local_18 = DAT_0048e824;
    local_14 = DAT_0048e828;
    local_10 = DAT_0048e82c;
    local_f = 0;
    local_b = 0;
    local_7 = 0;
    local_5 = 0;
    local_4c = DAT_0048e830;
    local_48 = DAT_0048e834;
    local_44 = DAT_0048e838;
    local_40 = 0;
    local_3c = 0;
    local_30._0_1_ = s_SE_E_00_WAV_0048e83c[0];
    local_30._1_1_ = s_SE_E_00_WAV_0048e83c[1];
    local_30._2_1_ = s_SE_E_00_WAV_0048e83c[2];
    local_30._3_1_ = s_SE_E_00_WAV_0048e83c[3];
    local_2c = s_SE_E_00_WAV_0048e83c[4];
    cStack_2b = s_SE_E_00_WAV_0048e83c[5];
    cStack_2a = s_SE_E_00_WAV_0048e83c[6];
    cStack_29 = s_SE_E_00_WAV_0048e83c[7];
    local_28[0] = s_SE_E_00_WAV_0048e83c[8];
    local_28[1] = s_SE_E_00_WAV_0048e83c[9];
    local_28[2] = s_SE_E_00_WAV_0048e83c[10];
    local_28[3] = s_SE_E_00_WAV_0048e83c[0xb];
    local_24 = 0;
    local_20 = 0;
    if (param_1 < 200) {
      if (param_1 < 100) {
        if (0x2a < param_1) {
          return 0;
        }
        local_18 = CONCAT13((char)(param_1 % 10) + '0',
                            CONCAT12((char)(param_1 / 10) + '0',(short)DAT_0048e824));
        local_38 = (LPCSTR)FUN_00418ed4(&local_18);
      }
      else {
        if (0x88 < param_1) {
          return 0;
        }
        local_48._3_1_ = (undefined1)((uint)DAT_0048e834 >> 0x18);
        local_48._0_3_ =
             CONCAT12((char)((param_1 + -100) % 10) + '0',
                      CONCAT11((char)((param_1 + -100) / 10) + '0',(char)DAT_0048e834));
        local_38 = (LPCSTR)FUN_00418ed4(&local_4c);
      }
    }
    else {
      if (0xd0 < param_1) {
        return 0;
      }
      local_2c = (char)s_SE_E_00_WAV_0048e83c._4_4_;
      cStack_2b = (char)((param_1 + -200) / 10) + '0';
      cStack_29 = SUB41(s_SE_E_00_WAV_0048e83c._4_4_,3);
      cStack_2a = (char)((param_1 + -200) % 10) + '0';
      local_38 = (LPCSTR)FUN_00418ed4(&local_30);
    }
    if (param_2 == 1) {
      if ((*(int *)this == param_1) || (param_3 != 0)) {
        sndPlaySoundA(local_38,local_1c | 0x10);
        BVar2 = 1;
      }
      else {
        FUN_00474652(this);
        *(int *)this = param_1;
        BVar2 = sndPlaySoundA(local_38,local_1c);
      }
    }
    else if (param_2 == 0xffff) {
      FUN_00474652(this);
      *(int *)this = param_1;
      BVar2 = sndPlaySoundA(local_38,local_1c);
    }
    else {
      FUN_00474652(this);
      if (param_2 == 0) {
        *(int *)this = param_1;
        BVar2 = sndPlaySoundA(local_38,local_1c | 8);
      }
      else {
        *(int *)this = param_1;
        do {
          BVar2 = sndPlaySoundA(local_38,local_1c | 0x10);
          if (BVar2 != 0) {
            local_34 = local_34 + 1;
          }
          FUN_0042c522(6);
        } while (local_34 < param_2);
        *(undefined4 *)this = 0xffffffff;
        BVar2 = 1;
      }
    }
  }
  else {
    BVar2 = 0;
  }
  return BVar2;
}

