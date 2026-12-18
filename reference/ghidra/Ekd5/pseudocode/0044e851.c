/* Ghidra pseudocode, not original source. Address: 0044e851 */

void __fastcall FUN_0044e851(void *param_1)

{
  char cVar1;
  byte bVar2;
  bool bVar3;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  byte bVar4;
  undefined4 extraout_ECX;
  byte bVar5;
  char local_8;
  
  *(undefined4 *)((int)param_1 + 0x504) = 0;
  bVar4 = 0;
  do {
    if (1 < bVar4) {
      return;
    }
    if (*(char *)((int)param_1 + 1) != '\0') {
      return;
    }
    FUN_0047eac4();
    if (bVar4 == 1) {
      FUN_0044ac28(param_1,*(char *)((int)param_1 + 2) + 1,1,0);
      *(undefined1 *)((int)param_1 + 0x10) = 2;
      FUN_0044c601();
      if (*(char *)((int)param_1 + 1) != '\0') {
        return;
      }
      for (bVar5 = 0x23; bVar5 < 0x73; bVar5 = bVar5 + 1) {
        FUN_0043c7d6((uint *)(&DAT_004b2c50 + (uint)bVar5 * 0x24));
        FUN_0043c975((uint *)(&DAT_004b2c50 + (uint)bVar5 * 0x24));
      }
      FUN_0044df61(1);
      for (bVar5 = 0x23; bVar5 < 0x73; bVar5 = bVar5 + 1) {
        FUN_0043cddd((int *)(&DAT_004b2c50 + (uint)bVar5 * 0x24));
      }
    }
    else if (bVar4 == 0) {
      *(undefined1 *)((int)param_1 + 0x10) = 1;
      FUN_0044c601();
      if (*(char *)((int)param_1 + 1) != '\0') {
        return;
      }
    }
    FUN_0044da7a((uint)(bVar4 == 0));
    for (local_8 = '\0'; (*(char *)((int)param_1 + 1) == '\0' && (local_8 < 's'));
        local_8 = local_8 + '\x01') {
      FUN_0047eac4();
      for (bVar5 = -(bVar4 != 0) & 0x23; bVar5 < (byte)((-(bVar4 != 0) & 0x50U) + 0x23);
          bVar5 = bVar5 + 1) {
        cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar5 * 0x24));
        if ((((cVar1 == '\x02') &&
             (bVar2 = FUN_00425ab0((int)(&DAT_004b2c50 + (uint)bVar5 * 0x24)),
             (uint)bVar2 == (int)local_8)) &&
            (cVar1 = FUN_00425ad0((int)(&DAT_004b2c50 + (uint)bVar5 * 0x24)), cVar1 != '\a')) &&
           ((bVar3 = FUN_00425af0(&DAT_004b2c50 + (uint)bVar5 * 0x24,4),
            CONCAT31(extraout_var,bVar3) == 0 &&
            (bVar3 = FUN_00425af0(&DAT_004b2c50 + (uint)bVar5 * 0x24,2),
            CONCAT31(extraout_var_00,bVar3) == 0)))) {
          if ((DAT_004b4230 & 4) == 0) {
            FUN_0042b81b(0);
            FUN_0043ad1c((uint *)(&DAT_004b2c50 + (uint)bVar5 * 0x24));
            SendMessageA(DAT_004b6a68,0x202,0,0);
            bVar3 = FUN_00425af0(&DAT_004b2c50 + (uint)bVar5 * 0x24,2);
            if (CONCAT31(extraout_var_01,bVar3) != 0) {
              FUN_0045b5fe(CONCAT31((int3)((uint)extraout_ECX >> 8),bVar5));
            }
          }
          FUN_0044cc03();
          if ((*(char *)((int)param_1 + 1) == '\0') &&
             (bVar3 = FUN_00425af0(&DAT_004b2c50 + (uint)bVar5 * 0x24,2),
             CONCAT31(extraout_var_02,bVar3) != 0)) {
            FUN_0043fcc9((int)(&DAT_004b2c50 + (uint)bVar5 * 0x24));
            FUN_0044c601();
          }
          break;
        }
      }
      if (*(int *)((int)param_1 + 0x504) != 0) {
        FUN_0044da7a((uint)(bVar4 == 0));
        *(undefined4 *)((int)param_1 + 0x504) = 0;
        local_8 = -1;
      }
    }
    bVar4 = bVar4 + 1;
  } while( true );
}

