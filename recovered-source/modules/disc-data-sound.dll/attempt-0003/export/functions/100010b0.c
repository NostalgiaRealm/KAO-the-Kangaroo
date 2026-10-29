/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 100010b0 FUN_100010b0
 * Signature and identifiers may be inferred. Body: 100010b0-10001192
 * Decompiler message: 
 */

undefined4 FUN_100010b0(undefined4 *param_1,undefined4 param_2,undefined4 param_3,int param_4)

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
    puVar2 = LocalAlloc(0x40,0x10);
    if (puVar2 == (undefined4 *)0x0) {
      return 1;
    }
    *puVar2 = *param_1;
    puVar2[1] = param_1[1];
    puVar2[2] = param_1[2];
    puVar2[3] = param_1[3];
  }
  if (0xf < DAT_10007e6c) {
    return 1;
  }
  *(undefined4 **)(param_4 + 8 + DAT_10007e6c * 0x14) = puVar2;
  *(undefined4 *)(param_4 + DAT_10007e6c * 0x14) = param_2;
  *(undefined4 *)(param_4 + 4 + DAT_10007e6c * 0x14) = param_3;
  uVar4 = 0xffffffff;
  pcVar6 = *(char **)(&DAT_10007d28 + DAT_10007e6c * 0x14);
  do {
    if (uVar4 == 0) break;
    uVar4 = uVar4 - 1;
    cVar1 = *pcVar6;
    pcVar6 = pcVar6 + 1;
  } while (cVar1 != '\0');
  uVar4 = ~uVar4;
  puVar3 = GlobalAlloc(0x40,uVar4);
  puVar2 = *(undefined4 **)(&DAT_10007d28 + DAT_10007e6c * 0x14);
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
  *(undefined4 **)(param_4 + DAT_10007e6c * 0x14) = puVar3;
  DAT_10007e6c = DAT_10007e6c + 1;
  return 1;
}

