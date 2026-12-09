/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ad54 FUN_1000ad54
 * Signature and identifiers may be inferred. Body: 1000ad54-1000ad88
 * Decompiler message: 
 */

uint __thiscall FUN_1000ad54(void *this,uint param_1,uint param_2)

{
  uint uVar1;
  undefined2 in_FPUControlWord;
  undefined4 local_8;
  
  local_8 = CONCAT22((short)((uint)this >> 0x10),in_FPUControlWord);
  uVar1 = FUN_1000adca(local_8);
  uVar1 = uVar1 & ~param_2 | param_1 & param_2;
  FUN_1000ae5c(uVar1);
  return uVar1;
}

