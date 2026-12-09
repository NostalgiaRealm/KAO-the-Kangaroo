/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00417edc FUN_00417edc
 * Signature and identifiers may be inferred. Body: 00417edc-00417f1d
 * Decompiler message: 
 */

void FUN_00417edc(int *param_1,int param_2,int param_3,uint param_4)

{
  COLORREF color;
  
  (**(code **)(*param_1 + 0x10))();
  FUN_00417ff8(param_1,5);
  color = FUN_004169e8(param_4);
  SetPixel((HDC)param_1[1],param_2,param_3,color);
  (**(code **)(*param_1 + 0xc))();
  return;
}

