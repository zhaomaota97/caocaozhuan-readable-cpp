/* Ghidra pseudocode, not original source. Address: 004112e9 */

char __cdecl FUN_004112e9(void *param_1)

{
  bool bVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined3 extraout_var;
  char cVar7;
  undefined1 local_14;
  uint local_10;
  uint local_8;
  
  uVar3 = FUN_004183f7(param_1,2);
  local_8 = uVar3 & 0xffff;
  if ((uVar3 & 0xffff) == 0x8000) {
    cVar7 = '\x05';
  }
  else {
    uVar4 = FUN_004183f7(param_1,0x23);
    if ((uVar4 & 0xffff) == 0x8000) {
      cVar7 = '\x05';
    }
    else {
      uVar5 = FUN_004183f7(param_1,4);
      if (uVar5 == 0x80000000) {
        cVar7 = '\x05';
      }
      else {
        uVar6 = FUN_004183f7(param_1,0x24);
        if ((uVar6 & 0xffff) == 0x8000) {
          cVar7 = '\x05';
        }
        else {
          bVar1 = FUN_0040b922();
          if (((CONCAT31(extraout_var,bVar1) != 0) && (0x3ff < (uVar3 & 0xffff))) &&
             ((uVar3 & 0xffff) < 0x403)) {
            local_8 = FUN_0045602b((int *)&DAT_004b5df0);
            local_8 = local_8 & 0xffff;
          }
          if ((local_8 == 0xffff) || (0x200 < local_8)) {
            cVar7 = '\0';
          }
          else {
            if ((uVar4 & 0xffff) < 7) {
              local_14 = (undefined1)uVar4;
              local_10 = FUN_00406d87(&DAT_004a1b68 + local_8 * 0x48,local_14);
            }
            else {
              bVar2 = FUN_00477adc((ushort *)(&DAT_004a1b68 + local_8 * 0x48));
              if (bVar2 == 0xff) {
                return 0;
              }
              local_10 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
            }
            if ((uVar6 & 0xffff) == 0) {
              cVar7 = '\x01' - (local_10 < uVar5);
            }
            else if ((uVar6 & 0xffff) == 1) {
              cVar7 = local_10 < uVar5;
            }
            else {
              cVar7 = local_10 == uVar5;
            }
          }
        }
      }
    }
  }
  return cVar7;
}

