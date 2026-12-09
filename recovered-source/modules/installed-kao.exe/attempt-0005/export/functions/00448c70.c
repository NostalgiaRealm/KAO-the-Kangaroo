/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00448c70 reviewed_ilt_target_00448c70
 * Signature and identifiers may be inferred. Body: 00448c70-00448d29
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reviewed_ilt_target_00448c70(int param_1,int param_2)

{
  if ((param_1 != 0) && (DAT_0055acf8 != 0)) {
    (*DAT_005ccda8)(7,1);
    (*DAT_005ccdbc)((float)_DAT_0055b1cc,(float)DAT_0055b1c8);
    (*DAT_005ccdc0)(DAT_0055ace4);
    if (DAT_0055ae50 != 0) {
      DAT_004de7e8 = (float)DAT_0055b1c8;
      return;
    }
    DAT_004de7e8 = 32767.0;
    return;
  }
  (*DAT_005ccda8)(7,0);
  if (DAT_0055acf8 * param_2 != 0) {
    DAT_004de7e8 = (float)DAT_0055b1c8;
    return;
  }
  DAT_004de7e8 = 32767.0;
  return;
}

