/* Ghidra pseudocode, not original source. Address: 0042739b */

void __cdecl FUN_0042739b(short param_1)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  undefined *puVar6;
  ushort uVar7;
  short local_18 [2];
  undefined2 *local_14;
  undefined4 local_10;
  short local_c [2];
  undefined *local_8;
  
  FUN_00426a3c(&DAT_0049cef8,0x70,0);
  uVar2 = 0;
  do {
    uVar3 = FUN_00426bb6(6);
    if (uVar3 <= uVar2) {
      local_14 = (undefined2 *)&DAT_0049cef8;
      local_10 = local_10 & 0xffff0000;
      while (((local_10 & 0xffff) < 4 && (uVar2 = FUN_0042a990(local_14), (uVar2 & 0x8000) == 0))) {
        local_10 = CONCAT22(local_10._2_2_,(ushort)local_10 + 1);
        local_14 = local_14 + 7;
      }
      return;
    }
    for (uVar3 = 0; uVar4 = FUN_00426bb6(4), uVar3 < uVar4; uVar3 = uVar3 + 1) {
      for (uVar4 = 0; uVar5 = FUN_00426bb6(2), uVar4 < uVar5; uVar4 = uVar4 + 1) {
        uVar5 = FUN_004270d3(uVar4,uVar3,uVar2);
        local_10._0_2_ = uVar5;
        if ((param_1 == 1) && ((char)uVar5 != -1)) {
          local_8 = FUN_00426db2(0x3000,uVar5 & 0xff);
          puVar6 = FUN_00426aa8(0x80);
          if (puVar6 == local_8) {
            return;
          }
          FUN_00428c1e(0x3000,uVar4,uVar3,uVar2,0,0,0,0,0,local_8);
        }
        uVar1 = local_10._2_2_;
        uVar5 = (ushort)local_10;
        uVar7 = (ushort)local_10 & 0xff00;
        local_10 = CONCAT22(local_10._2_2_,(ushort)local_10) & 0xffffff00;
        uVar5 = uVar5 & 0xff00;
        if (uVar5 < 0xf201) {
          if ((uVar5 == 0xf200) || (uVar5 == 0xf100)) goto LAB_00427598;
        }
        else if (uVar5 < 0xf401) {
          if ((uVar5 == 0xf400) || (uVar5 == 0xf300)) goto LAB_00427598;
        }
        else if (uVar5 < 0xf601) {
          if ((uVar5 == 0xf600) || (uVar5 == 0xf500)) {
LAB_00427598:
            uVar7 = uVar7 + 0xf00;
            local_10 = CONCAT22(uVar1,uVar7);
            local_14 = (undefined2 *)(&DAT_0049cef8 + ((int)(uint)uVar7 >> 8) * 0xe);
            FUN_0042a9b0(local_14,0x8000,0x8000);
            FUN_0042ac50(local_14,uVar4);
            FUN_0042ad90(local_14,uVar3);
            local_18[0] = uVar3 + 4;
            local_c[0] = uVar4 + 4;
            FUN_004272c5(local_c,local_18,uVar2 + 9);
            local_18[0] = local_18[0] + 0x28;
            FUN_0042adb0(local_14,local_c[0] + -0x18);
            FUN_0042aa40(local_14,local_18[0]);
            FUN_0042acd0(local_14,0x50);
            FUN_0042aa60(local_14,0x48);
          }
        }
        else if ((uVar5 == 0xf700) || (uVar5 == 0xf800)) goto LAB_00427598;
      }
    }
    uVar2 = uVar2 + 1;
  } while( true );
}

