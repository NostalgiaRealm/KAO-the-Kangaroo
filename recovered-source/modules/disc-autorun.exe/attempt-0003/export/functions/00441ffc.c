/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00441ffc reviewed_launcher_00441ffc
 * Signature and identifiers may be inferred. Body: 00441ffc-0044204a
 * Decompiler message: 
 */

void reviewed_launcher_00441ffc(int *param_1,int *param_2)

{
  undefined4 uVar1;
  
  uVar1 = FUN_00402fbc(param_2,(int)&PTR_FUN_0043f54c);
  if ((char)uVar1 == '\0') {
    FUN_0040fe70(param_1,param_2);
  }
  else {
    FUN_004428c4((int)param_1,(char)param_2[7]);
    FUN_004428a4((int)param_1,param_2[4]);
    FUN_00442754((int)param_1,param_2[3]);
    *(short *)(param_1 + 2) = (short)param_2[2];
  }
  return;
}

