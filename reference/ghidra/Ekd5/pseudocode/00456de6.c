/* Ghidra pseudocode, not original source. Address: 00456de6 */

void FUN_00456de6(void)

{
  byte bVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined4 *puVar4;
  uint uVar5;
  char local_130;
  char local_128;
  undefined4 *local_124;
  int local_120 [65];
  uint local_1c;
  uint local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485698;
  local_10 = ExceptionList;
  local_14 = local_14 & 0xffffff00;
  ExceptionList = &local_10;
  while ((local_14 & 0xff) < 0xfa) {
    FUN_00418cd0(&local_1c,(&DAT_004b3d21)[(local_14 & 0xff) * 5],
                 (&DAT_004b3d22)[(local_14 & 0xff) * 5]);
    bVar1 = (&DAT_004b3d25)[(local_14 & 0xff) * 5];
    local_18 = CONCAT31(local_18._1_3_,bVar1);
    if (bVar1 != 0xff) {
      if (bVar1 < 4) {
        iVar2 = FUN_0047fa40(&DAT_004aeb38,0,0,4);
        *(undefined1 *)
         (iVar2 + 8000 + (local_1c & 0xff) + (local_1c >> 8 & 0xff) * (uint)DAT_004b422c) =
             (undefined1)local_18;
      }
      else {
        FUN_004032b0(local_120);
        local_8 = 0;
        FUN_0041fb35(local_120,(uint *)s_GATE_E5_0048bbb8);
        puVar3 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
        FUN_0041fc89(local_120,(local_18 & 0xff) * 2 + -8,puVar3);
        FUN_004192c5(local_120);
        local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
        for (local_128 = -1; local_128 < '\x02'; local_128 = local_128 + '\x01') {
          for (local_130 = -1; local_130 < '\x02'; local_130 = local_130 + '\x01') {
            if ((((-1 < (int)((local_1c & 0xff) + (int)local_130)) &&
                 ((int)((local_1c & 0xff) + (int)local_130) < (int)(uint)DAT_004b422c)) &&
                (-1 < (int)((local_1c >> 8 & 0xff) + (int)local_128))) &&
               ((int)((local_1c >> 8 & 0xff) + (int)local_128) < (int)(uint)DAT_004b422d)) {
              puVar4 = (undefined4 *)
                       FUN_0047fa40(&DAT_004ae4a8,
                                    (((local_1c >> 8 & 0xff) + (int)local_128) * (uint)DAT_004b422c
                                    + (local_1c & 0xff) + (int)local_130) * 0x900,0,4);
              FUN_0047fcfd(local_124,puVar4,0x900);
            }
            local_124 = local_124 + 0x240;
          }
        }
        local_8 = 0xffffffff;
        FUN_004032d0(local_120);
      }
      uVar5 = local_14 & 0xff;
      iVar2 = FUN_0047fa40(&DAT_004aeb38,0,0,4);
      *(undefined *)
       (iVar2 + 0x640 + (local_1c & 0xff) + (local_1c >> 8 & 0xff) * (uint)DAT_004b422c) =
           (&DAT_004b3d23)[uVar5 * 5];
    }
    local_14 = CONCAT31(local_14._1_3_,(char)local_14 + '\x01');
  }
  ExceptionList = local_10;
  return;
}

