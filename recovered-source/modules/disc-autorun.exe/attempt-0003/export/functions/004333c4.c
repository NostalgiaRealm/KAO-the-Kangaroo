/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004333c4 reviewed_launcher_004333c4
 * Signature and identifiers may be inferred. Body: 004333c4-0043342e
 * Decompiler message: 
 */

void reviewed_launcher_004333c4(int *param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  char cVar3;
  int aiStack_1c [2];
  int aiStack_14 [2];
  
  if (*(int *)(param_2 + 0xc) == 0) {
    cVar3 = '\0';
    FUN_00406df4(*(undefined4 *)(param_2 + 8),aiStack_14);
    FUN_0042be60(param_1,aiStack_14,aiStack_1c);
    iVar1 = FUN_0042fc04((int)param_1,aiStack_1c,0,cVar3);
    if (iVar1 != 0) {
      uVar2 = FUN_0042d260(iVar1,0x7b,0,*(undefined4 *)(param_2 + 8));
      *(undefined4 *)(param_2 + 0xc) = uVar2;
    }
    if (*(int *)(param_2 + 0xc) == 0) {
      reviewed_launcher_0042e240(param_1,param_2);
    }
  }
  return;
}

