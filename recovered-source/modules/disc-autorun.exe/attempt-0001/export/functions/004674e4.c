/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004674e4 FUN_004674e4
 * Signature and identifiers may be inferred. Body: 004674e4-004675a8
 * Decompiler message: 
 */

void FUN_004674e4(int *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  char cVar3;
  int iVar4;
  int *piVar5;
  
  FUN_0046720c(param_1,0xda);
  FUN_0046722c(param_1,*(int *)((int)param_1 + 0xe9) * 2 + 6);
  FUN_004671dc(param_1,(char)*(undefined4 *)((int)param_1 + 0xe9));
  piVar5 = (int *)((int)param_1 + 0xed);
  for (iVar4 = 0; iVar4 < *(int *)((int)param_1 + 0xe9); iVar4 = iVar4 + 1) {
    puVar1 = (undefined4 *)*piVar5;
    FUN_004671dc(param_1,(char)*puVar1);
    iVar2 = puVar1[5];
    cVar3 = (char)puVar1[6];
    if (*(int *)((int)param_1 + 0xd9) != 0) {
      if (*(int *)((int)param_1 + 0x131) == 0) {
        cVar3 = '\0';
        if ((*(int *)((int)param_1 + 0x139) != 0) && (param_1[0x2b] == 0)) {
          iVar2 = 0;
        }
      }
      else {
        iVar2 = 0;
      }
    }
    FUN_004671dc(param_1,cVar3 + (char)(iVar2 << 4));
    piVar5 = piVar5 + 1;
  }
  FUN_004671dc(param_1,(char)*(undefined4 *)((int)param_1 + 0x131));
  FUN_004671dc(param_1,(char)*(undefined4 *)((int)param_1 + 0x135));
  FUN_004671dc(param_1,(char)(*(int *)((int)param_1 + 0x139) << 4) +
                       (char)*(undefined4 *)((int)param_1 + 0x13d));
  return;
}

