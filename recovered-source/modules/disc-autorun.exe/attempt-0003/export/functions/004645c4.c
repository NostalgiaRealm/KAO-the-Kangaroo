/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004645c4 FUN_004645c4
 * Signature and identifiers may be inferred. Body: 004645c4-004645fc
 * Decompiler message: 
 */

void FUN_004645c4(int param_1,int param_2,short *param_3,int param_4,int *param_5)

{
  *(undefined1 *)(*param_5 + param_4) =
       *(undefined1 *)
        (*(int *)(param_1 + 0x136) + 0x80 +
        ((int)*param_3 * **(int **)(param_2 + 0x50) + 4 >> 3 & 0x3ffU));
  return;
}

