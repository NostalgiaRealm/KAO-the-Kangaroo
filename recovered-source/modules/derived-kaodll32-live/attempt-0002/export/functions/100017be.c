/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100017be FUN_100017be
 * Signature and identifiers may be inferred. Body: 100017be-10001827
 * Decompiler message: 
 */

undefined4 FUN_100017be(void)

{
  int iVar1;
  
  if (DAT_100155f8 == 1) {
    iVar1 = __chdrive(DAT_10017a20);
    if (iVar1 == -1) {
      return 1;
    }
    iVar1 = __chdir(s_C__Program_Files__x86__KAO_the_K_10017a70);
    if (iVar1 == -1) {
      return 1;
    }
    DAT_100155f8 = 0;
  }
  return 0;
}

