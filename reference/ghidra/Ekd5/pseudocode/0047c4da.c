/* Ghidra pseudocode, not original source. Address: 0047c4da */

/* Library Function - Multiple Matches With Same Base Name
    public: __thiscall std::_Vector_val<struct std::_Simple_types<class std::shared_ptr<struct
   Concurrency::details::_Task_impl<unsigned char> > > >::_Vector_val<struct
   std::_Simple_types<class std::shared_ptr<struct Concurrency::details::_Task_impl<unsigned char> >
   > >(void)
    public: __thiscall std::_Vector_val<struct std::_Simple_types<class std::shared_ptr<struct
   Concurrency::details::_Task_impl<struct std::pair<unsigned char,class
   Concurrency::details::_CancellationTokenState *> > > > >::_Vector_val<struct
   std::_Simple_types<class std::shared_ptr<struct Concurrency::details::_Task_impl<struct
   std::pair<unsigned char,class Concurrency::details::_CancellationTokenState *> > > > >(void)
   
   Libraries: Visual Studio 2012 Debug, Visual Studio 2012 Release */

undefined4 * __fastcall _Vector_val<>(undefined4 *param_1)

{
  FUN_0047c260(param_1);
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  return param_1;
}

