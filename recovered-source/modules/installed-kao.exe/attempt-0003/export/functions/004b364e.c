/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b364e FUN_004b364e
 * Signature and identifiers may be inferred. Body: 004b364e-004b369f
 * Decompiler message: 
 */

undefined4 FUN_004b364e(undefined1 *param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined1 *local_24;
  int local_20;
  undefined1 *local_1c;
  undefined4 local_18;
  
  local_1c = param_1;
  local_24 = param_1;
  local_18 = 0x42;
  local_20 = 0x7fffffff;
  uVar1 = FUN_004b7dd0(&local_24,param_2,&stack0x0000000c);
  local_20 = local_20 + -1;
  if (local_20 < 0) {
    FUN_004b7cbb(0,&local_24);
  }
  else {
    *local_24 = 0;
  }
  return uVar1;
}

