/* Ghidra pseudocode, not original source. Address: 0047fd40 */

uint __cdecl FUN_0047fd40(undefined4 *param_1)

{
  char cVar1;
  bool bVar2;
  uint uVar3;
  
  bVar2 = false;
  uVar3 = 0;
  do {
    cVar1 = *(char *)*param_1;
    if (cVar1 == ' ') {
      uVar3 = uVar3 | 8;
LAB_0047fd8c:
      *param_1 = (char *)*param_1 + 1;
    }
    else {
      if (cVar1 == '#') {
        uVar3 = uVar3 | 0x10;
        goto LAB_0047fd8c;
      }
      if (cVar1 == '+') {
        uVar3 = uVar3 | 2;
        goto LAB_0047fd8c;
      }
      if (cVar1 == '-') {
        uVar3 = uVar3 | 1;
        goto LAB_0047fd8c;
      }
      if (cVar1 == '0') {
        uVar3 = uVar3 | 4;
        goto LAB_0047fd8c;
      }
      if (cVar1 == '=') {
        uVar3 = uVar3 | 0x80;
        goto LAB_0047fd8c;
      }
      bVar2 = true;
    }
    if (bVar2) {
      if ((uVar3 & 0x81) != 0) {
        uVar3 = uVar3 & 0xfffffffb;
      }
      if ((uVar3 & 2) != 0) {
        uVar3 = uVar3 & 0xfffffff7;
      }
      return uVar3;
    }
  } while( true );
}

