/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0044aa40 reviewed_ilt_target_0044aa40
 * Signature and identifiers may be inferred. Body: 0044aa40-0044aaaf
 * Decompiler message: 
 */

uint reviewed_ilt_target_0044aa40(void)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = DAT_00557d38;
  if ((((DAT_00557d38 != 0) && (DAT_00557d38 != 3)) && (DAT_00557d38 != 4)) && (DAT_00557d38 != 0xf)
     ) {
    uVar2 = DAT_005581ac;
    if (DAT_00557d38 == 0xe) {
      if ((int)DAT_005581ac < 1) {
        return DAT_005581ac & 0xffffff00;
      }
    }
    else if (DAT_00557d38 == 1) {
      if ((int)DAT_005581ac < 1) {
        return DAT_005581ac & 0xffffff00;
      }
    }
    else if (DAT_00557d38 == 0x10) {
      if ((int)DAT_005581ac < 1) {
        return DAT_005581ac & 0xffffff00;
      }
    }
    else {
      uVar2 = DAT_005581b0;
      if (DAT_00557d38 == 0xc) {
        if ((int)DAT_005581b0 < 1) {
          return DAT_005581b0 & 0xffffff00;
        }
      }
      else {
        uVar1 = DAT_00557d38;
        if ((DAT_00557d38 != 0xd) || (uVar1 = DAT_005581b0, (int)DAT_005581b0 < 1)) {
          return uVar1 & 0xffffff00;
        }
      }
    }
  }
  return CONCAT31((int3)(uVar2 >> 8),1);
}

