/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00434104 FUN_00434104
 * Signature and identifiers may be inferred. Body: 00434104-00434146
 * Decompiler message: 
 */

void FUN_00434104(int param_1,int *param_2)

{
  int *piVar1;
  
  FUN_00403ae8(param_2);
  if (*(int *)(param_1 + 4) != 0) {
    if (*(int *)(*(int *)(param_1 + 4) + 8) == 0) {
      piVar1 = FUN_0040b130((int *)&DAT_004072f0,'\x01',(undefined4 *)PTR_PTR_0047cbdc);
      FUN_0040359c(piVar1);
    }
    FUN_00403b3c(param_2,*(undefined4 **)(*(int *)(param_1 + 4) + 8));
  }
  return;
}

