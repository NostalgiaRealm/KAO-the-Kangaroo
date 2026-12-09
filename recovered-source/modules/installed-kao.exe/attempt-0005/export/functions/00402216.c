/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402216 reviewed_ilt_target_00464490
 * Signature and identifiers may be inferred. Body: 00402216-0040221a
 * Decompiler message: 
 */

uint reviewed_ilt_target_00464490(uint param_1,int param_2,uint param_3)

{
  if (param_3 <= param_1) {
    param_1 = (param_1 - param_2) % (param_3 - param_2) + param_2;
  }
  return param_1;
}

