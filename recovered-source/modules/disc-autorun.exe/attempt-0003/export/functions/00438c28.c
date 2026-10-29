/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00438c28 FUN_00438c28
 * Signature and identifiers may be inferred. Body: 00438c28-00438c64
 * Decompiler message: 
 */

undefined4 FUN_00438c28(int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  
  iVar1 = FUN_0041139c(param_1);
  iVar2 = FUN_0041139c(param_2);
  if (iVar1 == iVar2) {
    uVar3 = FUN_0041139c(param_1);
    uVar4 = FUN_00407ee0((int *)param_1[1],(int *)param_2[1],uVar3);
    if ((char)uVar4 != '\0') {
      return CONCAT31((int3)((uint)uVar4 >> 8),1);
    }
  }
  return 0;
}

