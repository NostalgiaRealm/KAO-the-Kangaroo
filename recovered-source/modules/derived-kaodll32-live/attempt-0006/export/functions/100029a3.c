/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100029a3 FUN_100029a3
 * Signature and identifiers may be inferred. Body: 100029a3-10002a14
 * Decompiler message: 
 */

undefined4 FUN_100029a3(void)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined4 uVar2;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  
  bVar1 = FUN_10002957(PTR_s_NOMOUSE_COM_100156d0);
  if (CONCAT31(extraout_var,bVar1) == 0) {
    bVar1 = FUN_10002957(PTR_s_NOMOUSE_SP_100156d4);
    if (CONCAT31(extraout_var_00,bVar1) == 0) {
      bVar1 = FUN_10002957(PTR_s_NOMOUSE_PIF_100156d8);
      if (CONCAT31(extraout_var_01,bVar1) == 0) {
        uVar2 = 0;
      }
      else {
        uVar2 = 1;
      }
    }
    else {
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}

