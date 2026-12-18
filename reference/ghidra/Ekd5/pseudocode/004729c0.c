/* Ghidra pseudocode, not original source. Address: 004729c0 */

/* Library Function - Single Match
    public: virtual __thiscall CMiniDockFrameWnd::~CMiniDockFrameWnd(void)
   
   Library: Visual Studio 2003 Debug */

void __thiscall CMiniDockFrameWnd::~CMiniDockFrameWnd(CMiniDockFrameWnd *this)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_00485a99;
  local_10 = ExceptionList;
  local_8 = 0;
  ExceptionList = &local_10;
  FUN_0040e1f0((undefined4 *)(this + 0x2028));
  local_8 = 0xffffffff;
  FUN_0040df90((int)this);
  ExceptionList = local_10;
  return;
}

