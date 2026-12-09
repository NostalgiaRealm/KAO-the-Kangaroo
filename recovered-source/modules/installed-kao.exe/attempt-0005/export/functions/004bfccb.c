/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bfccb FUN_004bfccb
 * Signature and identifiers may be inferred. Body: 004bfccb-004bfcfb
 * Decompiler message: 
 */

undefined4 FUN_004bfccb(byte param_1,uint param_2,byte param_3)

{
  if ((*(byte *)((int)&DAT_00647fe0 + param_1 + 1) & param_3) == 0) {
    if (param_2 == 0) {
      param_2 = 0;
    }
    else {
      param_2 = *(ushort *)(&DAT_004e08fa + (uint)param_1 * 2) & param_2;
    }
    if (param_2 == 0) {
      return 0;
    }
  }
  return 1;
}

