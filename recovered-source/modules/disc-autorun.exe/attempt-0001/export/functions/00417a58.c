/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00417a58 FUN_00417a58
 * Signature and identifiers may be inferred. Body: 00417a58-00417a8e
 * Decompiler message: 
 */

void FUN_00417a58(int *param_1,RECT *param_2)

{
  HBRUSH hbr;
  
  (**(code **)(*param_1 + 0x10))();
  FUN_00417ff8(param_1,9);
  hbr = (HBRUSH)FUN_004176ac(param_1[5]);
  FrameRect((HDC)param_1[1],param_2,hbr);
  (**(code **)(*param_1 + 0xc))();
  return;
}

