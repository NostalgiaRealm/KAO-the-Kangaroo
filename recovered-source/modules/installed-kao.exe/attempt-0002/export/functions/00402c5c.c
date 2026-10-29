/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402c5c thunk_FUN_0041aff0
 * Signature and identifiers may be inferred. Body: 00402c5c-00402c60
 * Decompiler message: 
 */

undefined4 thunk_FUN_0041aff0(uint param_1,undefined4 *param_2)

{
  if (param_1 % 0x32 == 0) {
    DAT_00523658 = 1;
    DAT_005235f4 = DAT_00557d3c;
    DAT_00522f70 = *param_2;
    DAT_00522f74 = param_2[1];
    DAT_00522f78 = param_2[2];
    thunk_FUN_0049e620(DAT_00523520,0,0,0,0,0);
    return 1;
  }
  return 0;
}

