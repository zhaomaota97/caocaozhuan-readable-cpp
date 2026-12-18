/* Ghidra pseudocode, not original source. Address: 0040ebd7 */

/* Library Function - Multiple Matches With Same Base Name
    public: void __thiscall CRect::MoveToXY(int,int)
    public: void __thiscall CRect::MoveToXY(struct tagPOINT)
   
   Library: Visual Studio */

void __thiscall MoveToXY(void *this,uint param_1,int param_2)

{
  FUN_0040eb54(this,param_1);
  FUN_0040eb97(this,param_2);
  return;
}

