/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10006e17 FUN_10006e17
 * Signature and identifiers may be inferred. Body: 10006e17-10006f30
 * Decompiler message: 
 */

ushort FUN_10006e17(void)

{
  ushort uVar1;
  bool bVar2;
  short sVar3;
  undefined3 extraout_var;
  
  DAT_10017df1 = 0;
  DAT_10017df2 = 0;
  uVar1 = 0;
  for (DAT_10017df0 = 0; DAT_10017df0 < DAT_10017de8; DAT_10017df0 = DAT_10017df0 + 1) {
    bVar2 = FUN_10006fe6();
    if ((CONCAT31(extraout_var,bVar2) & 0xffff) == 0) {
      for (DAT_10017df1 = 0; DAT_10017df1 < 8; DAT_10017df1 = DAT_10017df1 + 1) {
        sVar3 = FUN_10007176();
        if ((sVar3 == 0) && ((DAT_100183f0 & 0x1f) == 5)) {
          (&DAT_10017dc0)[(uint)uVar1 * 3] = DAT_10017df0;
          (&DAT_10017dc1)[(uint)uVar1 * 3] = DAT_10017df1;
          (&DAT_10017dc2)[(uint)uVar1 * 3] = DAT_10017df2;
          uVar1 = uVar1 + 1;
        }
      }
    }
  }
  (&DAT_10017dc0)[(uint)uVar1 * 3] = 0;
  (&DAT_10017dc1)[(uint)uVar1 * 3] = 0;
  (&DAT_10017dc2)[(uint)uVar1 * 3] = 0;
  return uVar1;
}

