/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100071e4 FUN_100071e4
 * Signature and identifiers may be inferred. Body: 100071e4-1000728e
 * Decompiler message: 
 */

uint FUN_100071e4(void)

{
  undefined *puVar1;
  uint uVar2;
  undefined2 extraout_var;
  
  puVar1 = FUN_10007052();
  puVar1[3] = 0;
  puVar1[0x30] = 0;
  puVar1[0x31] = DAT_10017df2 << 5;
  FUN_10003483((uint *)s__ASTstURd_100161a8);
  FUN_100065e5((int)puVar1);
  uVar2 = FUN_10006993((int)puVar1,5);
  if (uVar2 == 0) {
    uVar2 = FUN_10003483((uint *)s__ASTstURdOK_100161b4);
    uVar2 = uVar2 & 0xffff0000;
  }
  else {
    FUN_10003483((uint *)s__ASTstURdERR_100161c0);
    if (uVar2 >> 0x10 == 0x3a) {
      uVar2 = CONCAT22(extraout_var,1);
    }
    else {
      uVar2 = CONCAT22(extraout_var,1);
    }
  }
  return uVar2;
}

