/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004372a0 FUN_004372a0
 * Signature and identifiers may be inferred. Body: 004372a0-004372e6
 * Decompiler message: 
 */

void FUN_004372a0(int param_1,int *param_2,char param_3)

{
  undefined4 uVar1;
  
  FUN_00414600(param_1,(int)param_2,param_3);
  if (param_3 == '\x01') {
    if (param_2 == *(int **)(param_1 + 0x2c)) {
      FUN_00437260(param_1,0);
    }
    else {
      uVar1 = FUN_00402fbc(param_2,(int)&PTR_FUN_00436bb8);
      if ((char)uVar1 != '\0') {
        FUN_00437308(param_1,(int)param_2);
      }
    }
  }
  return;
}

