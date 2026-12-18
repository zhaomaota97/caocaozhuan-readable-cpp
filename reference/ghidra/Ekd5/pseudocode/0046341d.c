/* Ghidra pseudocode, not original source. Address: 0046341d */

/* Library Function - Multiple Matches With Same Base Name
    public: void __thiscall CRect::MoveToXY(int,int)
    public: void __thiscall CRect::MoveToXY(struct tagPOINT)
   
   Library: Visual Studio */

void __thiscall MoveToXY(void *this,undefined4 param_1,undefined4 param_2)

{
  FUN_0046337d(this,param_1);
  FUN_004633cf(this,param_2);
  return;
}

