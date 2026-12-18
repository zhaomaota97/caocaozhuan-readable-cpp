/* Ghidra pseudocode, not original source. Address: 00421f04 */

void __thiscall FUN_00421f04(void *this,char param_1,undefined1 *param_2)

{
  undefined1 uVar1;
  bool bVar2;
  uint uVar3;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined1 *puVar4;
  undefined2 *puVar5;
  undefined8 uVar6;
  undefined2 local_134 [2];
  undefined8 local_130;
  undefined1 local_128;
  byte bStack_127;
  uint uStack_124;
  int local_120 [65];
  byte *local_1c;
  HGLOBAL local_18;
  DWORD local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004852a2;
  local_10 = ExceptionList;
  if (param_1 == '\x01') {
    ExceptionList = &local_10;
    FUN_004032b0(local_120);
    local_8 = 0;
    FUN_0041fb35(local_120,(uint *)s_UNIT_SPC_E5_0048bbd0);
    local_14 = 0;
    FUN_0045f710(&local_128);
    uStack_124 = uStack_124 & 0xffffff00;
    while (((uStack_124 & 0xff) < 0x74 && (*(char *)((int)this + (uStack_124 & 0xff) + 0xd) != -1)))
    {
      puVar4 = param_2;
      uVar3 = FUN_0043fc48((int *)(&DAT_004b2c50 +
                                  (uint)*(byte *)((int)this + (uStack_124 & 0xff) + 0xd) * 0x24));
      local_14 = FUN_0041fc89(local_120,uVar3 & 0xff,puVar4);
      if (((*(byte *)((int)this + (uStack_124 & 0xff) + 0x255) & 0xc0) == 0x40) &&
         (*(char *)((int)this + (uStack_124 & 0xff) + 0x255) == *(char *)((int)this + 0x254))) {
        local_14 = 0x1b00;
switchD_0042213d_default:
        bVar2 = FUN_00425af0(&DAT_004b2c50 +
                             (uint)*(byte *)((int)this + (uStack_124 & 0xff) + 0xd) * 0x24,2);
        if ((CONCAT31(extraout_var,bVar2) != 0) &&
           (bVar2 = FUN_00425af0(&DAT_004b2c50 +
                                 (uint)*(byte *)((int)this + (uStack_124 & 0xff) + 0xd) * 0x24,4),
           CONCAT31(extraout_var_00,bVar2) != 0)) {
          FUN_00430480(param_2 + local_14,0x30,0x30,4);
        }
        puVar4 = (undefined1 *)
                 FUN_00403360((int)(&DAT_004b2c50 +
                                   (uint)*(byte *)((int)this + (uStack_124 & 0xff) + 0xd) * 0x24));
        puVar4 = FUN_004065a0(&local_128,puVar4);
        uVar6 = FUN_0044fa7e(CONCAT22((short)((uint)puVar4 >> 0x10),CONCAT11(bStack_127,local_128)))
        ;
        local_130._0_4_ = (byte *)uVar6;
        local_1c = (byte *)local_130;
        local_130._4_4_ = (HGLOBAL)((ulonglong)uVar6 >> 0x20);
        local_18 = local_130._4_4_;
        local_130 = uVar6;
        puVar5 = FUN_0044fa1f(local_134,
                              CONCAT22((short)((ulonglong)uVar6 >> 0x10),
                                       CONCAT11(bStack_127,local_128)));
        FUN_004065a0(&local_128,(undefined1 *)puVar5);
        FUN_0041e5db();
        FUN_004036f9(CONCAT11(bStack_127,local_128) & 0xff,(uint)bStack_127);
        FUN_0045137c(local_1c,local_18,0x30,0x30,
                     CONCAT31((int3)((uint)(param_2 + local_14) >> 8),
                              *(undefined1 *)((int)this + (uStack_124 & 0xff) + 0xd)),
                     (undefined4 *)(param_2 + local_14));
        if (*(int *)((int)this + (uStack_124 & 0xff) * 4 + 0x84) < 1) {
          if (*(int *)((int)this + (uStack_124 & 0xff) * 4 + 0x84) < 0) {
            if (*(char *)((int)this + (uStack_124 & 0xff) + 0x255) == -0x70) {
              uVar3 = -*(int *)((int)this + (uStack_124 & 0xff) * 4 + 0x84);
              FUN_0044faf1(CONCAT31((int3)(uVar3 >> 8),
                                    *(undefined1 *)((int)this + (uStack_124 & 0xff) + 0xd)),uVar3,
                           0x45,0x18);
            }
            else {
              uVar3 = -*(int *)((int)this + (uStack_124 & 0xff) * 4 + 0x84);
              FUN_0044faf1(CONCAT31((int3)(uVar3 >> 8),
                                    *(undefined1 *)((int)this + (uStack_124 & 0xff) + 0xd)),uVar3,
                           0x12,0x18);
            }
          }
        }
        else if (*(char *)((int)this + (uStack_124 & 0xff) + 0x255) == 'P') {
          uVar3 = *(uint *)((int)this + (uStack_124 & 0xff) * 4 + 0x84);
          FUN_0044faf1(CONCAT31((int3)(uVar3 >> 8),
                                *(undefined1 *)((int)this + (uStack_124 & 0xff) + 0xd)),uVar3,0x45,
                       0x18);
        }
        else {
          uVar3 = *(uint *)((int)this + (uStack_124 & 0xff) * 4 + 0x84);
          FUN_0044faf1(CONCAT31((int3)(uVar3 >> 8),
                                *(undefined1 *)((int)this + (uStack_124 & 0xff) + 0xd)),uVar3,0x12,
                       0x18);
        }
        FUN_0041e5f6();
      }
      else {
        if (((*(byte *)((int)this + (uStack_124 & 0xff) + 0x255) & 0xc0) == 0x80) &&
           (*(char *)((int)this + (uStack_124 & 0xff) + 0x255) == *(char *)((int)this + 0x254))) {
          local_14 = 0x2400;
          goto switchD_0042213d_default;
        }
        if (*(char *)((int)this + (uStack_124 & 0xff) + 0x255) == '\0') {
          uVar1 = FUN_0043e320((int)(&DAT_004b2c50 +
                                    (uint)*(byte *)((int)this + (uStack_124 & 0xff) + 0xd) * 0x24));
          switch(uVar1) {
          case 0:
            local_14 = 0x900;
            break;
          case 1:
            local_14 = 0x1200;
            FUN_0041ee53(0x30,0x30,(int)(param_2 + 0x1200),(int)(param_2 + 0x1b00));
            local_14 = local_14 + 0x900;
            break;
          case 2:
            local_14 = 0;
            break;
          case 3:
            local_14 = 0x1200;
          }
          goto switchD_0042213d_default;
        }
      }
      uStack_124 = CONCAT31(uStack_124._1_3_,(char)uStack_124 + '\x01');
    }
    FUN_004192c5(local_120);
    local_8 = 0xffffffff;
    FUN_004032d0(local_120);
  }
  ExceptionList = local_10;
  return;
}

