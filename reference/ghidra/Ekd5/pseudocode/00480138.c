/* Ghidra pseudocode, not original source. Address: 00480138 */

int __cdecl FUN_00480138(undefined *param_1,char *param_2,uint *param_3)

{
  char *pcVar1;
  char cVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint *puVar7;
  uint *puVar8;
  uint uVar9;
  int local_10;
  uint local_c;
  int local_8;
  
  local_8 = 0;
  cVar2 = *param_2;
  pcVar1 = param_2;
  puVar7 = param_3;
  do {
    if (cVar2 == '\0') {
      return local_8;
    }
    local_10 = 0;
    puVar8 = puVar7;
    if (*pcVar1 == '%') {
      param_2 = pcVar1 + 1;
      if (*param_2 == '%') {
        cVar2 = *param_2;
        param_2 = pcVar1 + 2;
        (*(code *)param_1)(cVar2);
        local_8 = local_8 + 1;
      }
      else {
        uVar3 = FUN_0047fd40(&param_2);
        uVar4 = FUN_0047fda3(&param_2);
        if (uVar4 == 0xffffffff) {
          uVar4 = *puVar7;
          puVar7 = puVar7 + 1;
        }
        local_c = FUN_0047fde2(&param_2);
        if (local_c == 0xffffffff) {
          local_c = *puVar7;
          puVar7 = puVar7 + 1;
        }
        iVar5 = FUN_0047fdff(&param_2);
        pcVar1 = param_2 + 1;
        cVar2 = *param_2;
        puVar8 = puVar7;
        param_2 = pcVar1;
        switch(cVar2) {
        case 'c':
          puVar8 = puVar7 + 1;
          (*(code *)param_1)((char)*puVar7);
          local_8 = local_8 + 1;
          break;
        case 'd':
        case 'i':
          uVar9 = uVar3 & 0xffffffef;
          if (iVar5 == 1) {
            uVar6 = *puVar7;
            puVar8 = puVar7 + 1;
            if ((int)uVar6 < 0) {
              uVar6 = -uVar6;
              uVar9 = uVar3 & 0xffffffed | 0x40;
            }
            iVar5 = FUN_0047fee2(param_1,uVar6,uVar9,uVar4,local_c,10,0);
            local_8 = local_8 + iVar5;
          }
          else {
            uVar6 = *puVar7;
            puVar8 = puVar7 + 1;
            if ((int)uVar6 < 0) {
              uVar6 = -uVar6;
              uVar9 = uVar3 & 0xffffffed | 0x40;
            }
            iVar5 = FUN_0047fee2(param_1,uVar6,uVar9,uVar4,local_c,10,0);
            local_8 = local_8 + iVar5;
          }
          break;
        case 'o':
          if (iVar5 == 1) {
            puVar8 = puVar7 + 1;
            iVar5 = FUN_0047fee2(param_1,*puVar7,uVar3 & 0xfffffff5,uVar4,local_c,8,0);
            local_8 = local_8 + iVar5;
          }
          else {
            puVar8 = puVar7 + 1;
            iVar5 = FUN_0047fee2(param_1,*puVar7,uVar3 & 0xfffffff5,uVar4,local_c,8,0);
            local_8 = local_8 + iVar5;
          }
          break;
        case 's':
          if (iVar5 == 2) {
            puVar8 = puVar7 + 1;
            uVar4 = FUN_00480061(param_1,(char *)*puVar7,uVar3,uVar4,local_c);
            local_8 = local_8 + uVar4;
          }
          else if (iVar5 == 3) {
            puVar8 = puVar7 + 1;
            uVar4 = FUN_00480061(param_1,(char *)*puVar7,uVar3,uVar4,local_c);
            local_8 = local_8 + uVar4;
          }
          else {
            puVar8 = puVar7 + 1;
            uVar4 = FUN_00480061(param_1,(char *)*puVar7,uVar3,uVar4,local_c);
            local_8 = local_8 + uVar4;
          }
          break;
        case 'u':
          if (iVar5 == 1) {
            puVar8 = puVar7 + 1;
            iVar5 = FUN_0047fee2(param_1,*puVar7,uVar3 & 0xffffffef,uVar4,local_c,10,0);
            local_8 = local_8 + iVar5;
          }
          else {
            puVar8 = puVar7 + 1;
            iVar5 = FUN_0047fee2(param_1,*puVar7,uVar3 & 0xffffffef,uVar4,local_c,10,0);
            local_8 = local_8 + iVar5;
          }
          break;
        case 'x':
          local_10 = 0x20;
        case 'X':
          uVar9 = uVar3 & 0xfffffff5;
          if ((uVar3 & 0x10) != 0) {
            uVar9 = uVar9 | 0x20;
          }
          puVar8 = puVar7 + 1;
          iVar5 = FUN_0047fee2(param_1,*puVar7,uVar9,uVar4,local_c,0x10,local_10);
          local_8 = local_8 + iVar5;
        }
      }
    }
    else {
      param_2 = pcVar1 + 1;
      (*(code *)param_1)(*pcVar1);
      local_8 = local_8 + 1;
    }
    cVar2 = *param_2;
    pcVar1 = param_2;
    puVar7 = puVar8;
  } while( true );
}

