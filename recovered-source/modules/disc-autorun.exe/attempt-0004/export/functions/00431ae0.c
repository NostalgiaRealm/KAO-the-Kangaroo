/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00431ae0 reviewed_launcher_00431ae0
 * Signature and identifiers may be inferred. Body: 00431ae0-00431b3b
 * Decompiler message: 
 */

void reviewed_launcher_00431ae0(int *param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  char cVar3;
  int aiStack_18 [2];
  
  piVar1 = *(int **)(param_2 + 8);
  if (*(byte *)(param_2 + 4) < 4) {
    if (piVar1[3] != 0) {
      func_0x0042cd08(piVar1[3],param_2);
    }
  }
  else if (*(byte *)(param_2 + 4) == 5) {
    cVar3 = '\0';
    FUN_0042be60(param_1,piVar1,aiStack_18);
    iVar2 = FUN_0042fc04((int)param_1,aiStack_18,0,cVar3);
    *(int *)(param_2 + 0xc) = iVar2;
    if (iVar2 == 0) {
      *(int **)(param_2 + 0xc) = param_1;
    }
  }
  return;
}

