/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 10003350 FUN_10003350
 * Signature and identifiers may be inferred. Body: 10003350-10003482
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_10003350(void)

{
  char *pcVar1;
  bool bVar2;
  UINT UVar3;
  undefined3 extraout_var;
  int iVar4;
  undefined4 uVar5;
  undefined1 local_3c [28];
  char *local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined1 *local_14;
  int local_10;
  LPCSTR local_c;
  undefined2 local_8;
  undefined2 uStack_6;
  
  local_c = &DAT_10015c60;
  local_20 = s_ABCDEFGHIJKLMNOPQRSTUVWXYZ_10015c64;
  local_14 = local_3c;
  local_1c = 0;
  FUN_10003483((uint *)s__NETWORK_Version__10015c80);
  pcVar1 = local_20;
  local_18 = (uint)local_18._2_2_ << 0x10;
  while (pcVar1[local_18 & 0xffff] != '\0') {
    local_10 = (byte)pcVar1[local_18 & 0xffff] - 0x41;
    *local_c = pcVar1[local_18 & 0xffff];
    *PTR_s_x__LASERLOK_LASERLOK_IN_100156bc = pcVar1[local_18 & 0xffff];
    UVar3 = GetDriveTypeA(local_c);
    _local_8 = CONCAT22(uStack_6,(short)UVar3);
    if (((UVar3 & 0xffff) == 4) &&
       (bVar2 = FUN_100032f6(PTR_s_x__LASERLOK_LASERLOK_IN_100156bc),
       CONCAT31(extraout_var,bVar2) == 0)) break;
    local_18 = CONCAT22(local_18._2_2_,(short)local_18 + 1);
  }
  if ((pcVar1[local_18 & 0xffff] == '\0') ||
     (iVar4 = FUN_100031d4(PTR_s_x__LASERLOK_LASERLOK_IN_100156bc), iVar4 != 0)) {
    uVar5 = 1;
  }
  else {
    _DAT_10015934 = 1;
    FUN_10003483((uint *)s__NET_Found__10015c94);
    uVar5 = 0;
  }
  return uVar5;
}

