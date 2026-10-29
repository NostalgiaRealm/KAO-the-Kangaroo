/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100016b0 enumeration_callback_100016b0
 * Signature and identifiers may be inferred. Body: 100016b0-100017ae
 * Decompiler message: 
 */

undefined4 enumeration_callback_100016b0(int param_1)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  uint uVar4;
  uint uVar5;
  char *pcVar6;
  char *pcVar7;
  CHAR aCStack_800 [1024];
  CHAR aCStack_400 [1024];
  
  OutputDebugStringA(aCStack_800);
  iVar2 = FUN_10001530();
  if ((iVar2 != 0) && (DAT_1000a260 < 0x10)) {
    uVar4 = 0xffffffff;
    pcVar3 = (char *)(param_1 + 300);
    do {
      if (uVar4 == 0) break;
      uVar4 = uVar4 - 1;
      cVar1 = *pcVar3;
      pcVar3 = pcVar3 + 1;
    } while (cVar1 != '\0');
    pcVar3 = _malloc(~uVar4 - 1);
    uVar4 = 0xffffffff;
    *(char **)(&DAT_1000a268 + DAT_1000a260 * 0x18) = pcVar3;
    pcVar6 = (char *)(param_1 + 300);
    do {
      pcVar7 = pcVar6;
      if (uVar4 == 0) break;
      uVar4 = uVar4 - 1;
      pcVar7 = pcVar6 + 1;
      cVar1 = *pcVar6;
      pcVar6 = pcVar7;
    } while (cVar1 != '\0');
    uVar4 = ~uVar4;
    pcVar6 = pcVar7 + -uVar4;
    for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
      *(undefined4 *)pcVar3 = *(undefined4 *)pcVar6;
      pcVar6 = pcVar6 + 4;
      pcVar3 = pcVar3 + 4;
    }
    for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
      *pcVar3 = *pcVar6;
      pcVar6 = pcVar6 + 1;
      pcVar3 = pcVar3 + 1;
    }
    iVar2 = DAT_1000a260 * 0x18;
    *(undefined4 *)(&DAT_1000a26c + iVar2) = 4;
    *(undefined4 *)(&DAT_1000a270 + iVar2) = *(undefined4 *)(param_1 + 4);
    *(undefined4 *)(&DAT_1000a274 + iVar2) = *(undefined4 *)(param_1 + 8);
    *(undefined4 *)(&DAT_1000a278 + iVar2) = *(undefined4 *)(param_1 + 0xc);
    *(undefined4 *)(&DAT_1000a27c + iVar2) = *(undefined4 *)(param_1 + 0x10);
    OutputDebugStringA(aCStack_400);
    DAT_1000a260 = DAT_1000a260 + 1;
  }
  return 1;
}

