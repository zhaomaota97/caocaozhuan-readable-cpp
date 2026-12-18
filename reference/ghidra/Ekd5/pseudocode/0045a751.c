/* Ghidra pseudocode, not original source. Address: 0045a751 */

undefined4 FUN_0045a751(int param_1,int param_2)

{
  undefined1 uVar1;
  undefined *this;
  undefined4 uVar2;
  undefined *puVar3;
  
  this = FUN_00456079(param_1);
  if (this == (undefined *)0xffffffff) {
    uVar2 = 0xffffffff;
  }
  else {
    puVar3 = FUN_00456079(param_2);
    if (puVar3 == (undefined *)0xffffffff) {
      uVar2 = 0xffffffff;
    }
    else {
      FUN_00406690(this,0x80);
      uVar1 = FUN_0041c2b0((int)puVar3);
      FUN_00443140(this,uVar1);
      uVar2 = 1;
    }
  }
  return uVar2;
}

