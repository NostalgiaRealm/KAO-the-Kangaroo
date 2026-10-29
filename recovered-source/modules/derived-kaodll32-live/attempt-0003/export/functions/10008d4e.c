/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10008d4e FUN_10008d4e
 * Signature and identifiers may be inferred. Body: 10008d4e-10008def;10008df5-10008e3b
 * Decompiler message: 
 */

undefined1 * FUN_10008d4e(void)

{
  bool bVar1;
  UINT UVar2;
  undefined3 extraout_var;
  int iVar3;
  int local_8;
  
  GetLogicalDriveStringsA(100,&DAT_10017cd8);
  local_8 = 0;
  do {
    if ((&DAT_10017cd8)[local_8] == '\0') {
      return &DAT_10017e00;
    }
    UVar2 = GetDriveTypeA(&DAT_10017cd8 + local_8);
    if (UVar2 == 5) {
      FUN_1000b080((uint *)&DAT_10017e00,(uint *)&DAT_10016410);
      FUN_1000bbd0(&DAT_10017e00,&DAT_10017cd8 + local_8,2);
      bVar1 = FUN_10008c68(&DAT_10017e00);
      if (CONCAT31(extraout_var,bVar1) != 0) {
        iVar3 = FUN_10008cf0();
        if (iVar3 != 0) {
          FUN_10003483((uint *)s__NTFound_10016418);
          return &DAT_10017e00;
        }
        FUN_10008bf7();
      }
    }
    for (; (&DAT_10017cd8)[local_8] != '\0'; local_8 = local_8 + 1) {
    }
    local_8 = local_8 + 1;
    DAT_10017e00 = 0;
    FUN_10003483((uint *)s__NTNotFound_10016424);
  } while( true );
}

