/* Ghidra pseudocode, not original source. Address: 0040b75f */

void __thiscall FUN_0040b75f(void *this,HDC param_1,int param_2,int param_3)

{
  ImageList_Draw(*(HIMAGELIST *)this,*(int *)((int)this + 4),param_1,param_2,param_3,0);
  return;
}

