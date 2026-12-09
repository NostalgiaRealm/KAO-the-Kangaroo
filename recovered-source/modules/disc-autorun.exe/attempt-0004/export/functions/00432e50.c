/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00432e50 FUN_00432e50
 * Signature and identifiers may be inferred. Body: 00432e50-00432e8e
 * Decompiler message: 
 */

void FUN_00432e50(int *param_1,int *param_2,char param_3)

{
  undefined4 uVar1;
  
  FUN_0042ddcc(param_1,param_2,param_3);
  uVar1 = FUN_00402fbc(param_2,(int)&PTR_reviewed_launcher_0043756c_00436db4);
  if (((char)uVar1 != '\0') && ((param_3 == '\0' || (param_1[0x54] == 0)))) {
    param_1[0x54] = param_2[0x17];
  }
  return;
}

