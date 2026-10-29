/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100093b6 FUN_100093b6
 * Signature and identifiers may be inferred. Body: 100093b6-100093e3;100093e9-100094c7
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_100093b6(void)

{
  undefined *puVar1;
  ushort *_Format;
  uint uVar2;
  int local_18;
  char local_14;
  uint local_c;
  byte local_8;
  
  if (DAT_1001592c == 0) {
    _DAT_100158a4 = (uint)DAT_10015890 + _DAT_10015894;
    puVar1 = FUN_1000938c();
    local_18 = 0x15;
    local_8 = 0;
    for (local_14 = '\x06'; local_14 != '\0'; local_14 = local_14 + -1) {
      local_8 = puVar1[local_18] ^ local_8;
      local_18 = local_18 + 2;
    }
    local_c = (uint)local_8;
    if (local_c == 0) {
      local_c = 2;
    }
    if (DAT_1001572c == 1) {
      local_c = 2;
    }
    if ((DAT_10015758 != 0) && (DAT_10015934 == 1)) {
      local_c = 2;
    }
    uVar2 = local_c;
    _Format = FUN_100026ee((ushort *)s_EnCd_F_C2___i__1001651c);
    _sprintf(s_F_SP__0__10017e38,(char *)_Format,uVar2);
    FUN_10003483((uint *)s_F_SP__0__10017e38);
  }
  else if (DAT_10015930 == 0) {
    local_c = (*DAT_1001bf00)();
  }
  else {
    local_c = 0;
  }
  return local_c;
}

