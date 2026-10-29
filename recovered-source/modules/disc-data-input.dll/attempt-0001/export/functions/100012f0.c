/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100012f0 FUN_100012f0
 * Signature and identifiers may be inferred. Body: 100012f0-100013d7
 * Decompiler message: 
 */

undefined4 __cdecl FUN_100012f0(undefined4 param_1)

{
  int iVar1;
  char *pcVar2;
  uint uVar3;
  undefined1 *puVar4;
  char *pcVar5;
  undefined1 auStack_400 [1024];
  
  if ((DAT_1000a55c != (int *)0x0) && ((char)DAT_1000a428 != '\0')) {
    do {
      iVar1 = (**(code **)(*DAT_1000a55c + 0x24))(DAT_1000a55c,0x100,param_1);
      if (iVar1 != -0x7ff8ffe2) break;
      iVar1 = (**(code **)(*DAT_1000a55c + 0x1c))(DAT_1000a55c);
      if (iVar1 < 0) {
        pcVar2 = FUN_100019a0(iVar1);
        uVar3 = DAT_1000a428 & 0xff;
        puVar4 = auStack_400;
        pcVar5 = s_bActive__i___DInput_keyboard_upd_100090d0;
        FUN_10003212(puVar4,(byte *)s_bActive__i___DInput_keyboard_upd_100090d0);
        (*DAT_1000a568)(auStack_400,puVar4,pcVar5,uVar3,iVar1,pcVar2);
        return 0;
      }
    } while (iVar1 == -0x7ff8ffe2);
    if (iVar1 < 0) {
      pcVar2 = FUN_100019a0(iVar1);
      uVar3 = DAT_1000a428 & 0xff;
      puVar4 = auStack_400;
      pcVar5 = s_bActive__i___DInput_keyboard_upd_10009118;
      FUN_10003212(puVar4,(byte *)s_bActive__i___DInput_keyboard_upd_10009118);
      (*DAT_1000a568)(auStack_400,puVar4,pcVar5,uVar3,iVar1,pcVar2);
      return 0;
    }
  }
  return 1;
}

