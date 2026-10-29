/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046bf2c FUN_0046bf2c
 * Signature and identifiers may be inferred. Body: 0046bf2c-0046c02d
 * Decompiler message: 
 */

void FUN_0046bf2c(int param_1,byte *param_2,int *param_3)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  byte *pbVar7;
  int iVar8;
  char *pcVar9;
  int iVar10;
  char local_518 [260];
  int aiStack_414 [257];
  
  if (*param_3 == 0) {
    iVar3 = (*(code *)**(undefined4 **)(param_1 + 4))(param_1,1,0x500);
    *param_3 = iVar3;
  }
  iVar3 = *param_3;
  iVar4 = 0;
  iVar10 = 1;
  pbVar7 = param_2;
  do {
    pbVar7 = pbVar7 + 1;
    pcVar9 = local_518 + iVar4;
    for (iVar5 = 1; iVar5 <= (int)(uint)*pbVar7; iVar5 = iVar5 + 1) {
      iVar4 = iVar4 + 1;
      *pcVar9 = (char)iVar10;
      pcVar9 = pcVar9 + 1;
    }
    iVar10 = iVar10 + 1;
  } while (iVar10 < 0x11);
  local_518[iVar4] = '\0';
  iVar10 = 0;
  iVar8 = (int)local_518[0];
  iVar5 = 0;
  while (local_518[iVar5] != '\0') {
    piVar6 = aiStack_414 + iVar5;
    for (pcVar9 = local_518 + iVar5; iVar8 == *pcVar9; pcVar9 = pcVar9 + 1) {
      *piVar6 = iVar10;
      iVar5 = iVar5 + 1;
      piVar6 = piVar6 + 1;
      iVar10 = iVar10 + 1;
    }
    iVar10 = iVar10 * 2;
    iVar8 = iVar8 + 1;
  }
  FUN_004592ec();
  iVar10 = 0;
  pcVar9 = local_518;
  pbVar7 = param_2 + 0x11;
  piVar6 = aiStack_414;
  if (0 < iVar4) {
    do {
      iVar5 = *piVar6;
      piVar6 = piVar6 + 1;
      iVar10 = iVar10 + 1;
      *(int *)(iVar3 + (uint)*pbVar7 * 4) = iVar5;
      bVar1 = *pbVar7;
      pbVar7 = pbVar7 + 1;
      cVar2 = *pcVar9;
      pcVar9 = pcVar9 + 1;
      *(char *)(iVar3 + 0x400 + (uint)bVar1) = cVar2;
    } while (iVar10 < iVar4);
  }
  return;
}

