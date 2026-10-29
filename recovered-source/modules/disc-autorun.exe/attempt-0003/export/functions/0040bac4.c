/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040bac4 FUN_0040bac4
 * Signature and identifiers may be inferred. Body: 0040bac4-0040bb23
 * Decompiler message: 
 */

int FUN_0040bac4(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int local_10;
  int local_c;
  
  local_10 = 0;
  iVar1 = local_10;
  if (0 < param_2) {
    iVar1 = FUN_00403d68(param_1);
    if (iVar1 < param_2) {
      param_2 = FUN_00403d68(param_1);
    }
    iVar1 = param_2;
    if (DAT_0047d5b8 != '\0') {
      FUN_0040b9ec(param_1,param_2,&local_c,&local_10);
      iVar2 = FUN_00403d68(param_1);
      iVar1 = local_10;
      if (iVar2 < local_10) {
        iVar1 = FUN_00403d68(param_1);
      }
    }
  }
  local_10 = iVar1;
  return local_10;
}

