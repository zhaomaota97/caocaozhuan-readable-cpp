/* Ghidra pseudocode, not original source. Address: 0041149d */

char __cdecl FUN_0041149d(void *param_1)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  undefined4 extraout_EDX;
  char cVar10;
  undefined1 local_28;
  undefined1 local_24;
  undefined1 local_20;
  undefined1 local_1c;
  undefined1 local_14;
  undefined1 local_c;
  
  uVar2 = FUN_004183f7(param_1,3);
  local_28 = (undefined1)uVar2;
  if ((uVar2 & 0xffff) == 0x8000) {
    cVar10 = '\x05';
  }
  else {
    uVar3 = FUN_004183f7(param_1,4);
    if (uVar3 == 0x80000000) {
      cVar10 = '\x05';
    }
    else {
      uVar4 = FUN_004183f7(param_1,0x24);
      if ((uVar4 & 0xffff) == 0x8000) {
        cVar10 = '\x05';
      }
      else {
        uVar5 = FUN_004183f7(param_1,0x3f);
        local_24 = (char)uVar5;
        if ((uVar5 & 0xffff) == 0x8000) {
          cVar10 = '\x05';
        }
        else {
          uVar6 = FUN_004183f7(param_1,4);
          if (uVar6 == 0x80000000) {
            cVar10 = '\x05';
          }
          else {
            uVar7 = FUN_004183f7(param_1,4);
            if (uVar7 == 0x80000000) {
              cVar10 = '\x05';
            }
            else {
              uVar8 = FUN_004183f7(param_1,4);
              if (uVar8 == 0x80000000) {
                cVar10 = '\x05';
              }
              else {
                uVar9 = FUN_004183f7(param_1,4);
                if (uVar9 == 0x80000000) {
                  cVar10 = '\x05';
                }
                else {
                  if ((uVar2 & 0xffff) == 0xffff) {
                    local_28 = 6;
                  }
                  if ((uVar5 & 0xffff) == 0xffff) {
                    local_24 = '\0';
                  }
                  local_20 = (undefined1)uVar9;
                  local_1c = (undefined1)uVar8;
                  local_c = (undefined1)uVar7;
                  local_14 = (undefined1)uVar6;
                  bVar1 = FUN_0044c8e6(CONCAT31((int3)((uVar5 & 0xffff) >> 8),local_28),local_24,
                                       local_14,local_c,
                                       CONCAT31((int3)((uVar2 & 0xffff) >> 8),local_1c),
                                       CONCAT31((int3)((uint)extraout_EDX >> 8),local_20));
                  uVar2 = (uint)bVar1;
                  if ((uVar4 & 0xffff) == 0) {
                    cVar10 = '\x01' - (uVar2 < uVar3);
                  }
                  else if ((uVar4 & 0xffff) == 1) {
                    cVar10 = uVar2 < uVar3;
                  }
                  else {
                    cVar10 = uVar2 == uVar3;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return cVar10;
}

