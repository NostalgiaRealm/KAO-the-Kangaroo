/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10009871 FUN_10009871
 * Signature and identifiers may be inferred. Body: 10009871-100098c6
 * Decompiler message: 
 */

void __cdecl FUN_10009871(undefined **param_1)

{
  VirtualFree(param_1[4],0,0x8000);
  if ((undefined **)PTR_LOOP_10020900 == param_1) {
    PTR_LOOP_10020900 = param_1[1];
  }
  if (param_1 != &PTR_LOOP_1001e8e0) {
    *(undefined **)param_1[1] = *param_1;
    *(undefined **)(*param_1 + 4) = param_1[1];
    HeapFree(DAT_100e068c,0,param_1);
    return;
  }
  DAT_1001e8f0 = 0xffffffff;
  return;
}

