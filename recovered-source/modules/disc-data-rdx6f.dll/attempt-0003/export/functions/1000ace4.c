/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000ace4 FUN_1000ace4
 * Signature and identifiers may be inferred. Body: 1000ace4-1000ad18
 * Decompiler message: 
 */

uint __thiscall FUN_1000ace4(void *this,uint param_1,uint param_2)

{
  uint uVar1;
  undefined2 in_FPUControlWord;
  undefined4 local_8;
  
  local_8 = CONCAT22((short)((uint)this >> 0x10),in_FPUControlWord);
  uVar1 = FUN_1000ad5a(local_8);
  uVar1 = uVar1 & ~param_2 | param_1 & param_2;
  FUN_1000adec(uVar1);
  return uVar1;
}

