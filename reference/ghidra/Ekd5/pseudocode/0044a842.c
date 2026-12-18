/* Ghidra pseudocode, not original source. Address: 0044a842 */

/* Library Function - Single Match
    public: void __thiscall CPane::SetBorders(struct tagRECT const *)
   
   Library: Visual Studio 2010 Debug */

void __thiscall CPane::SetBorders(CPane *this,tagRECT *param_1)

{
  *(LONG *)(this + 0x50c) = param_1->left;
  *(LONG *)(this + 0x514) = param_1->right;
  *(LONG *)(this + 0x510) = param_1->top;
  *(LONG *)(this + 0x518) = param_1->bottom;
  return;
}

