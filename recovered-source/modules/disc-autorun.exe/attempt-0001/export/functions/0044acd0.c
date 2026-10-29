/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044acd0 FUN_0044acd0
 * Signature and identifiers may be inferred. Body: 0044acd0-0044ad07
 * Decompiler message: 
 */

void FUN_0044acd0(int param_1,UINT param_2,undefined1 param_3)

{
  UINT_PTR UVar1;
  
  FUN_0044ad08(param_1);
  UVar1 = SetTimer((HWND)0x0,0,param_2,FUN_00448cdc);
  *(short *)(param_1 + 0x7a) = (short)UVar1;
  *(undefined1 *)(param_1 + 0x79) = param_3;
  if (*(short *)(param_1 + 0x7a) == 0) {
    FUN_0044aea4(param_1);
  }
  return;
}

