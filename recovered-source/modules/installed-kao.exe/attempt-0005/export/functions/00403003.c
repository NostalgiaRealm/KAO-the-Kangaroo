/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00403003 thunk_FUN_00429840
 * Signature and identifiers may be inferred. Body: 00403003-00403007
 * Decompiler message: 
 */

void thunk_FUN_00429840(int param_1,int param_2)

{
  if ((param_1 != 0) != (DAT_0052486c != 0)) {
    if (param_2 == 0) {
      if (DAT_0052486c != 0) {
        DAT_005248dc._2_2_ = DAT_005248dc._2_2_ - DAT_00578d1c._2_2_;
        DAT_0052486c = param_1;
        return;
      }
      DAT_005248dc._2_2_ = DAT_005248dc._2_2_ + DAT_00578d1c._2_2_;
    }
    DAT_0052486c = param_1;
  }
  return;
}

