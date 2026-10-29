/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00465a7c FUN_00465a7c
 * Signature and identifiers may be inferred. Body: 00465a7c-00465b8e
 * Decompiler message: 
 */

undefined4 FUN_00465a7c(int *param_1)

{
  int *piVar1;
  byte bVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  byte *pbVar6;
  uint uVar7;
  
  puVar3 = (undefined4 *)param_1[5];
  pbVar6 = (byte *)*puVar3;
  iVar5 = puVar3[1];
  while( true ) {
    if (iVar5 == 0) {
      iVar5 = (*(code *)puVar3[3])(param_1);
      if (iVar5 == 0) {
        return 0;
      }
      pbVar6 = (byte *)*puVar3;
      iVar5 = puVar3[1];
    }
    bVar2 = *pbVar6;
    while( true ) {
      iVar5 = iVar5 + -1;
      pbVar6 = pbVar6 + 1;
      if (bVar2 == 0xff) break;
      piVar1 = (int *)(*(int *)((int)param_1 + 0x1aa) + 0x5c);
      *piVar1 = *piVar1 + 1;
      *puVar3 = pbVar6;
      puVar3[1] = iVar5;
      if (iVar5 == 0) {
        iVar5 = (*(code *)puVar3[3])(param_1);
        if (iVar5 == 0) {
          return 0;
        }
        pbVar6 = (byte *)*puVar3;
        iVar5 = puVar3[1];
      }
      bVar2 = *pbVar6;
    }
    do {
      if (iVar5 == 0) {
        iVar5 = (*(code *)puVar3[3])(param_1);
        if (iVar5 == 0) {
          return 0;
        }
        pbVar6 = (byte *)*puVar3;
        iVar5 = puVar3[1];
      }
      uVar7 = (uint)*pbVar6;
      pbVar6 = pbVar6 + 1;
      iVar5 = iVar5 + -1;
    } while (uVar7 == 0xff);
    if (uVar7 != 0) break;
    piVar1 = (int *)(*(int *)((int)param_1 + 0x1aa) + 0x5c);
    *piVar1 = *piVar1 + 2;
    *puVar3 = pbVar6;
    puVar3[1] = iVar5;
  }
  if (*(int *)(*(int *)((int)param_1 + 0x1aa) + 0x5c) != 0) {
    iVar4 = *param_1;
    *(undefined4 *)(iVar4 + 0x14) = 0x70;
    *(undefined4 *)(iVar4 + 0x18) = *(undefined4 *)(*(int *)((int)param_1 + 0x1aa) + 0x5c);
    *(uint *)(iVar4 + 0x1c) = uVar7;
    (**(code **)(*param_1 + 4))(param_1,0xffffffff);
    *(undefined4 *)(*(int *)((int)param_1 + 0x1aa) + 0x5c) = 0;
  }
  *(uint *)((int)param_1 + 0x192) = uVar7;
  *puVar3 = pbVar6;
  puVar3[1] = iVar5;
  return 1;
}

