/* Ghidra pseudocode, not original source. Address: 00442b03 */

undefined4 __thiscall
FUN_00442b03(void *this,undefined1 param_1,undefined1 param_2,int param_3,int param_4)

{
  char cVar1;
  uint uVar2;
  undefined2 *puVar3;
  undefined2 local_10 [2];
  undefined2 local_c [2];
  undefined1 local_8;
  undefined1 local_7;
  
  FUN_0045f710(&local_8);
  if (param_4 == 0) {
    cVar1 = FUN_00418c90((int)this);
    if (cVar1 == '\x01') {
      FUN_00443120(this,2);
      FUN_0043fd34(this,param_3);
      FUN_00418cd0(local_c,param_1,param_2);
      uVar2 = FUN_0043b470(this);
      puVar3 = FUN_0043f040(local_10,CONCAT22((short)(uVar2 >> 0x10),local_c[0]),uVar2);
      FUN_004065a0(&local_8,(undefined1 *)puVar3);
      param_1 = local_8;
      param_2 = local_7;
    }
    else {
      cVar1 = FUN_00418c90((int)this);
      if (cVar1 == '\x02') {
        FUN_00435900((byte *)((int)this + 6),0xff);
        FUN_0043fcc9((int)this);
      }
    }
    *(undefined1 *)((int)this + 6) = param_1;
    *(undefined1 *)((int)this + 7) = param_2;
    FUN_00435900((byte *)((int)this + 6),*(byte *)((int)this + 4));
    FUN_0043fcc9((int)this);
  }
  return 1;
}

