/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402eb4 thunk_FUN_004968c0
 * Signature and identifiers may be inferred. Body: 00402eb4-00402eb8
 * Decompiler message: 
 */

void thunk_FUN_004968c0(int param_1,int param_2,undefined2 param_3,undefined1 param_4,
                       undefined1 param_5,undefined2 param_6,undefined1 param_7,undefined1 param_8,
                       undefined2 param_9,undefined1 param_10,undefined1 param_11,
                       undefined2 param_12)

{
  undefined2 *puVar1;
  
  puVar1 = (undefined2 *)(*(int *)(param_1 + 0x14) + param_2 * 0x10);
  *puVar1 = param_3;
  *(undefined1 *)(puVar1 + 1) = param_4;
  *(undefined1 *)((int)puVar1 + 3) = param_5;
  puVar1[2] = param_6;
  *(undefined1 *)(puVar1 + 3) = param_7;
  *(undefined1 *)((int)puVar1 + 7) = param_8;
  puVar1[4] = param_9;
  *(undefined1 *)(puVar1 + 5) = param_10;
  *(undefined1 *)((int)puVar1 + 0xb) = param_11;
  puVar1[6] = param_12;
  return;
}

