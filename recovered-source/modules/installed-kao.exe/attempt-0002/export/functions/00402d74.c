/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402d74 reviewed_ilt_target_0049ce80
 * Signature and identifiers may be inferred. Body: 00402d74-00402d78
 * Decompiler message: 
 */

undefined4
reviewed_ilt_target_0049ce80(undefined4 *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  uint uVar4;
  uint uVar5;
  char *pcVar6;
  undefined4 *puVar7;
  
  puVar2 = (undefined4 *)0x0;
  if (param_1 != (undefined4 *)0x0) {
    puVar2 = (undefined4 *)CallDLL(0x40,0x10);
    if (puVar2 == (undefined4 *)0x0) {
      return 1;
    }
    *puVar2 = *param_1;
    puVar2[1] = param_1[1];
    puVar2[2] = param_1[2];
    puVar2[3] = param_1[3];
  }
  if (0xf < DAT_005e355c) {
    return 1;
  }
  *(undefined4 **)(param_4 + 8 + DAT_005e355c * 0x14) = puVar2;
  *(undefined4 *)(param_4 + DAT_005e355c * 0x14) = param_2;
  *(undefined4 *)(param_4 + 4 + DAT_005e355c * 0x14) = param_3;
  uVar4 = 0xffffffff;
  pcVar6 = *(char **)(&DAT_005e3418 + DAT_005e355c * 0x14);
  do {
    if (uVar4 == 0) break;
    uVar4 = uVar4 - 1;
    cVar1 = *pcVar6;
    pcVar6 = pcVar6 + 1;
  } while (cVar1 != '\0');
  uVar4 = ~uVar4;
  puVar3 = (undefined4 *)CallDLL(0x40,uVar4);
  puVar2 = *(undefined4 **)(&DAT_005e3418 + DAT_005e355c * 0x14);
  puVar7 = puVar3;
  for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
    *puVar7 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar7 = puVar7 + 1;
  }
  for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
    *(undefined1 *)puVar7 = *(undefined1 *)puVar2;
    puVar2 = (undefined4 *)((int)puVar2 + 1);
    puVar7 = (undefined4 *)((int)puVar7 + 1);
  }
  *(undefined4 **)(param_4 + DAT_005e355c * 0x14) = puVar3;
  DAT_005e355c = DAT_005e355c + 1;
  return 1;
}

