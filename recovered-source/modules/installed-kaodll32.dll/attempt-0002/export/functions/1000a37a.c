/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000a37a FUN_1000a37a
 * Signature and identifiers may be inferred. Body: 1000a37a-1000a441
 * Decompiler message: 
 */

short __cdecl FUN_1000a37a(int param_1)

{
  int iVar1;
  int iVar2;
  short sVar3;
  SIZE_T SVar4;
  short *psVar5;
  
  SVar4 = DAT_10016575 + 100;
  psVar5 = FUN_1000a442(SVar4);
  if (psVar5 == (short *)0x0) {
    sVar3 = 1;
  }
  else {
    iVar1 = *(int *)(&DAT_10016585 + param_1 * 0x24);
    iVar2 = *(int *)(&DAT_10016589 + param_1 * 0x24);
    FUN_1000a16f((int)psVar5,iVar1,iVar2,DAT_10016569,DAT_10016565,DAT_1001657d,DAT_10016575);
    sVar3 = FUN_1000a2ab(DAT_10016579 + iVar1,(iVar2 - iVar1) + 1,psVar5);
    FUN_1000a47f(psVar5,SVar4);
  }
  return sVar3;
}

