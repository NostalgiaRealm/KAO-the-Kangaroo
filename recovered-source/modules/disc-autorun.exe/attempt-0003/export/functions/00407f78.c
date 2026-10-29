/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00407f78 FUN_00407f78
 * Signature and identifiers may be inferred. Body: 00407f78-00407faa
 * Decompiler message: 
 */

void FUN_00407f78(undefined *param_1,int *param_2)

{
  uint cchLength;
  undefined4 *puVar1;
  
  cchLength = FUN_00403d68((int)param_1);
  puVar1 = (undefined4 *)FUN_00403f2c(param_1);
  FUN_00403bd0(param_2,puVar1,cchLength);
  if (0 < (int)cchLength) {
    CharLowerBuffA((LPSTR)*param_2,cchLength);
  }
  return;
}

