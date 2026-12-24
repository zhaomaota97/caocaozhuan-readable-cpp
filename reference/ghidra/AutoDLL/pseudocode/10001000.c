/* Ghidra pseudocode, not original source. Address: 10001000 */


undefined4 __cdecl FUN_10001000(char *param_1,char *param_2)

{
  char cVar1;
  uint in_EAX;
  undefined3 uVar2;
  char cVar3;
  
  cVar1 = *param_1;
  do {
    if (cVar1 == '\0') {
LAB_1000103e:
      if (*param_2 == '\0') {
        return CONCAT31((int3)(in_EAX >> 8),1);
      }
LAB_10001049:
      return in_EAX & 0xffffff00;
    }
    cVar1 = *param_2;
    uVar2 = (undefined3)(in_EAX >> 8);
    in_EAX = CONCAT31(uVar2,cVar1);
    cVar3 = *param_1;
    if (cVar1 == '\0') {
      if (cVar3 != '\0') goto LAB_10001049;
      goto LAB_1000103e;
    }
    param_1 = param_1 + 1;
    param_2 = param_2 + 1;
    if ((byte)(cVar3 + 0xbfU) < 0x1a) {
      cVar3 = cVar3 + ' ';
    }
    if ((byte)(cVar1 + 0xbfU) < 0x1a) {
      in_EAX = CONCAT31(uVar2,cVar1 + ' ');
    }
    if (cVar3 != (char)in_EAX) goto LAB_10001049;
    cVar1 = *param_1;
  } while( true );
}

