/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00457640 FUN_00457640
 * Signature and identifiers may be inferred. Body: 00457640-004576d8
 * Decompiler message: 
 */

void FUN_00457640(int *param_1,int *param_2)

{
  byte bVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  uVar2 = FUN_00402fbc(param_2,(int)&PTR_FUN_0045352c);
  if ((char)uVar2 == '\0') {
    FUN_0040fe70(param_1,param_2);
  }
  else {
    iVar3 = FUN_004573dc((int)param_2);
    FUN_004573f8((int)param_1,(byte)iVar3);
    iVar3 = FUN_004574b0((int)param_2);
    FUN_004574d0((int)param_1,iVar3);
    iVar3 = FUN_0045750c((int)param_2);
    FUN_0045752c((int)param_1,iVar3);
    iVar3 = FUN_00457568((int)param_2);
    FUN_00457588((int)param_1,iVar3);
    bVar1 = FUN_00457434((int)param_2);
    FUN_0045744c((int)param_1,bVar1);
    iVar3 = 0;
    do {
      iVar4 = FUN_004575c4((int)param_2,(byte)iVar3);
      FUN_004575ec((int)param_1,(byte)iVar3,iVar4);
      iVar3 = iVar3 + 1;
    } while (iVar3 != 0x20);
  }
  return;
}

