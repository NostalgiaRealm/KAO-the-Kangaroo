/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004beaf3 FUN_004beaf3
 * Signature and identifiers may be inferred. Body: 004beaf3-004bec8b
 * Decompiler message: 
 */

undefined4 FUN_004beaf3(undefined4 param_1)

{
  byte *pbVar1;
  byte bVar2;
  byte bVar3;
  int iVar4;
  int *piVar5;
  uint uVar6;
  int iVar7;
  byte *pbVar8;
  int iVar9;
  byte *pbVar10;
  undefined4 *puVar11;
  uint local_1c;
  byte local_16 [14];
  uint local_8;
  
  iVar4 = FUN_004bec8c(param_1);
  if (iVar4 == DAT_00647e4c) {
    return 0;
  }
  if (iVar4 != 0) {
    iVar9 = 0;
    piVar5 = &DAT_004e32f8;
    do {
      if (*piVar5 == iVar4) {
        puVar11 = &DAT_00647fe0;
        for (iVar7 = 0x40; iVar7 != 0; iVar7 = iVar7 + -1) {
          *puVar11 = 0;
          puVar11 = puVar11 + 1;
        }
        local_8 = 0;
        iVar9 = iVar9 * 0x30;
        *(undefined1 *)puVar11 = 0;
        pbVar10 = (byte *)(iVar9 + 0x4e3308);
        do {
          bVar2 = *pbVar10;
          pbVar8 = pbVar10;
          while ((bVar2 != 0 && (bVar2 = pbVar8[1], bVar2 != 0))) {
            uVar6 = (uint)*pbVar8;
            if (uVar6 <= bVar2) {
              bVar3 = (&DAT_004e32f0)[local_8];
              do {
                pbVar1 = (byte *)((int)&DAT_00647fe0 + uVar6 + 1);
                *pbVar1 = *pbVar1 | bVar3;
                uVar6 = uVar6 + 1;
              } while (uVar6 <= bVar2);
            }
            pbVar8 = pbVar8 + 2;
            bVar2 = *pbVar8;
          }
          local_8 = local_8 + 1;
          pbVar10 = pbVar10 + 8;
        } while (local_8 < 4);
        DAT_00647edc = 1;
        DAT_00647e4c = iVar4;
        DAT_006480e4 = FUN_004becd6(iVar4);
        DAT_00647ed0 = *(undefined4 *)(iVar9 + 0x4e32fc);
        DAT_00647ed4 = *(undefined4 *)(iVar9 + 0x4e3300);
        DAT_00647ed8 = *(undefined4 *)(iVar9 + 0x4e3304);
        goto LAB_004bec7b;
      }
      piVar5 = piVar5 + 0xc;
      iVar9 = iVar9 + 1;
    } while (piVar5 < (int *)0x4e33e8);
    iVar9 = CallDLL(iVar4,&local_1c);
    if (iVar9 == 1) {
      puVar11 = &DAT_00647fe0;
      DAT_00647e4c = iVar4;
      for (iVar9 = 0x40; iVar9 != 0; iVar9 = iVar9 + -1) {
        *puVar11 = 0;
        puVar11 = puVar11 + 1;
      }
      *(undefined1 *)puVar11 = 0;
      DAT_006480e4 = 0;
      if (local_1c < 2) {
        DAT_00647edc = 0;
      }
      else {
        if (local_16[0] != 0) {
          pbVar10 = local_16 + 1;
          do {
            bVar2 = *pbVar10;
            if (bVar2 == 0) break;
            for (uVar6 = (uint)pbVar10[-1]; uVar6 <= bVar2; uVar6 = uVar6 + 1) {
              pbVar8 = (byte *)((int)&DAT_00647fe0 + uVar6 + 1);
              *pbVar8 = *pbVar8 | 4;
            }
            pbVar8 = pbVar10 + 1;
            pbVar10 = pbVar10 + 2;
          } while (*pbVar8 != 0);
        }
        uVar6 = 1;
        do {
          pbVar10 = (byte *)((int)&DAT_00647fe0 + uVar6 + 1);
          *pbVar10 = *pbVar10 | 8;
          uVar6 = uVar6 + 1;
        } while (uVar6 < 0xff);
        DAT_006480e4 = FUN_004becd6(iVar4);
        DAT_00647edc = 1;
      }
      DAT_00647ed0 = 0;
      DAT_00647ed4 = 0;
      DAT_00647ed8 = 0;
      goto LAB_004bec7b;
    }
    if (DAT_00647e10 == 0) {
      return 0xffffffff;
    }
  }
  FUN_004bed09();
LAB_004bec7b:
  FUN_004bed32();
  return 0;
}

