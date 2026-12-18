/* Ghidra pseudocode, not original source. Address: 0040133e */

/* Library Function - Single Match
    public: __thiscall ATL::CAtlWinModule::~CAtlWinModule(void)
   
   Library: Visual Studio 2003 Debug */

void __thiscall ATL::CAtlWinModule::~CAtlWinModule(CAtlWinModule *this)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_00484ee9;
  local_10 = ExceptionList;
  local_8 = 0;
  ExceptionList = &local_10;
  FUN_004016ab(this);
  local_8 = 0xffffffff;
  FUN_0042b510();
  ExceptionList = local_10;
  return;
}

