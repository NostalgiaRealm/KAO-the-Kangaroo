/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100016dc FUN_100016dc
 * Signature and identifiers may be inferred. Body: 100016dc-1000173e
 * Decompiler message: 
 */

undefined4 FUN_100016dc(void)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined3 extraout_var;
  
  iVar2 = FUN_1000aaf0(s_C__Program_Files__x86__KAO_the_K_10017a70,0xff);
  if (iVar2 == 0) {
    uVar3 = 1;
  }
  else {
    cVar1 = FUN_1000167f((byte *)s_C__Program_Files__x86__KAO_the_K_10017a70);
    DAT_10017a20 = CONCAT31(extraout_var,cVar1);
    iVar2 = __getdrive();
    if (iVar2 == DAT_10017a20) {
      uVar3 = 0;
    }
    else {
      uVar3 = 1;
    }
  }
  return uVar3;
}

