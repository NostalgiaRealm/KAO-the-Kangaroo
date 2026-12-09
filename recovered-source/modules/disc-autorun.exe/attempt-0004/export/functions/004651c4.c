/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004651c4 FUN_004651c4
 * Signature and identifiers may be inferred. Body: 004651c4-00465354
 * Decompiler message: 
 */

undefined4 FUN_004651c4(int *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  byte bVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  byte *pbVar8;
  
  puVar2 = (undefined4 *)param_1[5];
  iVar5 = puVar2[1];
  pbVar8 = (byte *)*puVar2;
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar2[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    iVar5 = puVar2[1];
    pbVar8 = (byte *)*puVar2;
  }
  iVar5 = iVar5 + -1;
  bVar4 = *pbVar8;
  pbVar8 = pbVar8 + 1;
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar2[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    iVar5 = puVar2[1];
    pbVar8 = (byte *)*puVar2;
  }
  iVar1 = (uint)bVar4 * 0x100 + (uint)*pbVar8;
  do {
    iVar1 = iVar1 + -2;
    pbVar8 = pbVar8 + 1;
    iVar5 = iVar5 + -1;
    if (iVar1 < 1) {
      *puVar2 = pbVar8;
      puVar2[1] = iVar5;
      return 1;
    }
    if (iVar5 == 0) {
      iVar5 = (*(code *)puVar2[3])(param_1);
      if (iVar5 == 0) {
        return 0;
      }
      iVar5 = puVar2[1];
      pbVar8 = (byte *)*puVar2;
    }
    uVar7 = (uint)*pbVar8;
    pbVar8 = pbVar8 + 1;
    iVar5 = iVar5 + -1;
    if (iVar5 == 0) {
      iVar5 = (*(code *)puVar2[3])(param_1);
      if (iVar5 == 0) {
        return 0;
      }
      iVar5 = puVar2[1];
      pbVar8 = (byte *)*puVar2;
    }
    bVar4 = *pbVar8;
    uVar6 = (uint)bVar4;
    iVar3 = *param_1;
    *(undefined4 *)(iVar3 + 0x14) = 0x4e;
    *(uint *)(iVar3 + 0x18) = uVar7;
    *(uint *)(iVar3 + 0x1c) = uVar6;
    (**(code **)(*param_1 + 4))(param_1,1);
    if (0x1f < uVar7) {
      iVar3 = *param_1;
      *(undefined4 *)(iVar3 + 0x14) = 0x1a;
      *(uint *)(iVar3 + 0x18) = uVar7;
      (**(code **)*param_1)();
    }
    if (uVar7 < 0x10) {
      *(byte *)((int)param_1 + uVar7 + 0xe0) = bVar4 & 0xf;
      bVar4 = (byte)((int)uVar6 >> 4);
      *(byte *)((int)param_1 + uVar7 + 0xf0) = bVar4;
      if (bVar4 < *(byte *)((int)param_1 + uVar7 + 0xe0)) {
        iVar3 = *param_1;
        *(undefined4 *)(iVar3 + 0x14) = 0x1b;
        *(uint *)(iVar3 + 0x18) = uVar6;
        (**(code **)*param_1)();
      }
    }
    else {
      *(byte *)((int)param_1 + uVar7 + 0xf0) = bVar4;
    }
  } while( true );
}

