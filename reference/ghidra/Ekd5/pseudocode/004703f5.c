/* Ghidra pseudocode, not original source. Address: 004703f5 */

void __thiscall FUN_004703f5(void *this,int param_1,int param_2)

{
  *(int *)((int)this + 0x18) = param_1;
  *(int *)((int)this + 0x1c) = param_2;
  SetWindowPos(*(HWND *)((int)this + 4),(HWND)0x0,param_1,param_2,0,0,5);
  return;
}

