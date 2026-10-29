/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402347 thunk_FUN_0044a7f0
 * Signature and identifiers may be inferred. Body: 00402347-0040234b
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0044a7f0(int param_1,undefined4 param_2,undefined4 param_3)

{
  DWORD DVar1;
  int iVar2;
  undefined **ppuVar3;
  
  DVar1 = timeGetTime();
  thunk_FUN_0042ebd0(s_Load_Time___6_2f_004d314c,(double)((float)DVar1 * 0.001));
  DAT_004d2d54 = 1;
  thunk_FUN_00406fb0();
  thunk_FUN_00451940();
  thunk_FUN_0045a1c0(0,0,1,0xffffffff,0);
  DAT_00557d40 = 0;
  DAT_004d2d54 = 1;
  thunk_FUN_0049e3e0();
  DAT_00557d60 = 0;
  DAT_00557d64 = 0;
  DAT_00557d68 = 0;
  DAT_00557d6c = 0;
  DAT_00557d50 = 0;
  DAT_00557d54 = 0;
  DAT_00557d58 = 0;
  DAT_00557d5c = 0;
  DAT_00557d70 = 0;
  DAT_00557d74 = 0;
  thunk_FUN_0049fdb0(1);
  if (param_1 != 0) {
    iVar2 = FUN_004c0fb0(param_1,s_movie_004d3144,5);
    if (iVar2 == 0) {
      thunk_FUN_0045c740();
      goto LAB_0044a8d7;
    }
  }
  thunk_FUN_00451a30(param_1,param_2,param_3);
LAB_0044a8d7:
  thunk_FUN_0049e3b0();
  _DAT_00557d30 = 0;
  _DAT_00557d34 = 0;
  if (DAT_0055ace8 != 0) {
    if (DAT_00557c88 == 0) {
      ppuVar3 = &PTR_s__ChooseVMU__004d8f00;
      if (DAT_005582f8 == 0) {
        ppuVar3 = &PTR_s__Continue__004d5ff8;
      }
      thunk_FUN_0045a1c0(ppuVar3,thunk_FUN_00449b50,1,0xffffffff,1);
      DAT_005582f8 = 0;
    }
    else {
      thunk_FUN_0045a1c0(DAT_00557c88,thunk_FUN_00449b50,1,DAT_00557cd0,1);
      DAT_00557c88 = 0;
      DAT_006473cc = DAT_00557d2c;
    }
    DAT_00557d40 = 1;
  }
  thunk_FUN_0049bcb0();
  DAT_005581b8 = 0;
  thunk_FUN_0045d2a0();
  _DAT_00557cf8 = thunk_FUN_004a4c90();
  thunk_FUN_004a4e00();
  DAT_00557d3c = 0;
  DVar1 = timeGetTime();
  thunk_FUN_0042ebd0(s_Load_Time___6_2f_004d314c,(double)((float)DVar1 * 0.001));
  return;
}

