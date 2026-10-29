/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10008f54 FUN_10008f54
 * Signature and identifiers may be inferred. Body: 10008f54-10009102
 * Decompiler message: 
 */

undefined4 FUN_10008f54(void)

{
  uint uVar1;
  char *pcVar2;
  ushort uVar3;
  ushort uVar4;
  int iVar5;
  undefined4 uVar6;
  char *pcVar7;
  uint local_18;
  
  uVar3 = 0;
  FUN_10008ab5(0x10);
  local_18 = 0x11;
  while (iVar5 = FUN_10008ed9(DAT_10017cb8), pcVar2 = DAT_10017cb8, iVar5 == 0) {
    uVar6 = FUN_10008a0c((int)DAT_10017cb8);
    uVar3 = (ushort)uVar6 ^ uVar3;
    uVar1 = local_18 + 1;
    FUN_10008ab5(local_18);
    local_18 = uVar1;
    if (DAT_100157c8 < uVar1) {
      FUN_10003483((uint *)s___NTCD_SIGN_not_found__10016430);
      return 1;
    }
  }
  pcVar7 = FUN_1000ac90((uint *)PTR_s__LASERLOK__Copyright__c__1992_19_100158e4);
  uVar4 = (short)pcVar7 + 8;
  if ((ushort)((ushort)(byte)pcVar2[uVar4 + 1] * 0x100 + (ushort)(byte)pcVar2[uVar4]) != uVar3) {
    FUN_10003483((uint *)s___NTCD_Prev_ChkSum_error__10016448);
    return 1;
  }
  uVar4 = 0;
  local_18 = local_18 + 0x270a;
  for (uVar3 = 0; uVar3 < 5; uVar3 = uVar3 + 1) {
    FUN_10008ab5(local_18);
    uVar6 = FUN_10008a0c((int)DAT_10017cb8);
    uVar4 = (ushort)uVar6 ^ uVar4;
    local_18 = local_18 + -1;
  }
  if (uVar4 != 0) {
    FUN_10003483((uint *)s___NTCD_Last5_ChkSum_error__10016464);
    return 1;
  }
  return 0;
}

