/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10001828 FUN_10001828
 * Signature and identifiers may be inferred. Body: 10001828-100018f0
 * Decompiler message: 
 */

undefined4 FUN_10001828(void)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  DWORD DVar4;
  undefined3 extraout_var;
  
  DAT_100155f8 = 0;
  iVar2 = FUN_100016dc();
  if (iVar2 == 0) {
    DVar4 = GetModuleFileNameA((HMODULE)0x0,s_C__Program_Files__x86__KAO_the_K_10017ba0,0xff);
    if (DVar4 == 0) {
      uVar3 = 1;
    }
    else {
      iVar2 = FUN_1000173f((uint *)s_C__Program_Files__x86__KAO_the_K_10017ba0);
      if (iVar2 == 0) {
        cVar1 = FUN_1000167f((byte *)s_C__Program_Files__x86__KAO_the_K_10017ba0);
        iVar2 = __chdrive(CONCAT31(extraout_var,cVar1));
        if (iVar2 == -1) {
          uVar3 = 1;
        }
        else {
          iVar2 = __chdir(s_C__Program_Files__x86__KAO_the_K_10017ba0);
          if (iVar2 == -1) {
            uVar3 = 1;
          }
          else {
            DAT_100155f8 = 1;
            uVar3 = 0;
          }
        }
      }
      else {
        uVar3 = 1;
      }
    }
  }
  else {
    uVar3 = 1;
  }
  return uVar3;
}

