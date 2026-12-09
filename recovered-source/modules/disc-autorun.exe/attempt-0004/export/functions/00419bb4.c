/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00419bb4 FUN_00419bb4
 * Signature and identifiers may be inferred. Body: 00419bb4-00419bfd
 * Decompiler message: 
 */

void FUN_00419bb4(int *param_1,int param_2)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar3 = param_1[2] + -1;
  if (-1 < iVar3) {
    do {
      piVar1 = (int *)FUN_0040f860(param_1,iVar3);
      uVar2 = thunk_FUN_00403054(*piVar1,param_2);
      if ((char)uVar2 != '\0') {
        FUN_0040473c((int)piVar1,&DAT_004197e0);
        FUN_0040f750(param_1,iVar3);
      }
      iVar3 = iVar3 + -1;
    } while (iVar3 != -1);
  }
  return;
}

