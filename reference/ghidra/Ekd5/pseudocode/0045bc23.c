/* Ghidra pseudocode, not original source. Address: 0045bc23 */

void __thiscall FUN_0045bc23(void *this,int param_1,uint param_2,undefined4 param_3)

{
  if (param_1 == 0x111) {
    switch(param_2 & 0xffff) {
    case 0x507:
      FUN_0045bab4((void *)((int)this + 0x24),1);
      break;
    case 0x508:
      FUN_0045bab4((void *)((int)this + 0x24),2);
      break;
    case 0x509:
      FUN_0045bab4((void *)((int)this + 0x24),3);
      break;
    case 0x50b:
      FUN_0045bab4((void *)((int)this + 0x24),4);
    }
  }
  (**(code **)(*(int *)this + 4))(param_1,param_2,param_3);
  return;
}

