/* Ghidra pseudocode, not original source. Address: 00448524 */

void __thiscall FUN_00448524(void *this,int param_1,undefined1 param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = (int)this + (uint)(param_1 != 0) * 0x2c + 4;
  iVar2 = (int)this + (uint)(param_1 == 0) * 0x2c + 4;
  switch(param_2) {
  case 0:
    FUN_00443ce6(this,iVar1,iVar2);
    break;
  case 1:
    FUN_00444ccf(this,iVar1,iVar2);
    break;
  case 2:
    FUN_00444a7c(this,iVar1,iVar2);
    break;
  case 3:
    FUN_00444939(this,iVar1,iVar2);
    break;
  case 4:
    FUN_00444dad(this,iVar1,iVar2);
    break;
  case 5:
    FUN_00443dff(this,iVar1,iVar2);
    break;
  case 6:
    FUN_00443f51(this,iVar1,iVar2);
    break;
  case 7:
    FUN_004440f1(this,iVar1,iVar2);
    break;
  case 8:
    FUN_004442ea(this,iVar1,iVar2);
    break;
  case 9:
    FUN_00444496(this,iVar1,iVar2);
    break;
  case 10:
    FUN_004446d1(this,iVar1,iVar2);
    break;
  case 0xb:
    FUN_00444243(this,iVar1,iVar2);
    break;
  case 0xc:
    FUN_00444bbf(this,iVar1,iVar2);
    break;
  case 0xd:
    FUN_00443d8d(this,iVar1,iVar2);
    break;
  case 0xe:
    FUN_00444eea(this,iVar1,iVar2);
    break;
  case 0xf:
    FUN_00445943(this,iVar1,iVar2);
  }
  return;
}

