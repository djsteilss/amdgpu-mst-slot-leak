/* Runs the VERBATIM v7.3.6 kernel functions (k_*.inc, extracted by script, unmodified)
 * in user space with stubbed hardware. -DFIXED uses the patched link_dpms.c functions. */
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include <errno.h>
typedef uint8_t u8; typedef int8_t s8;
struct list_head { struct list_head *next, *prev; };
#define container_of(p,t,m) ((t*)((char*)(p)-offsetof(t,m)))
#define list_for_each_entry(pos,head,member) for(pos=container_of((head)->next,__typeof__(*pos),member); &pos->member!=(head); pos=container_of(pos->member.next,__typeof__(*pos),member))
static void list_add_tail(struct list_head *n, struct list_head *h){ n->prev=h->prev; n->next=h; h->prev->next=n; h->prev=n; }
static void list_del(struct list_head *n){ n->prev->next=n->next; n->next->prev=n->prev; }
struct drm_dp_mst_port { int alive; };
enum { DRM_DP_MST_PAYLOAD_ALLOCATION_NONE, DRM_DP_MST_PAYLOAD_ALLOCATION_LOCAL, DRM_DP_MST_PAYLOAD_ALLOCATION_DFP, DRM_DP_MST_PAYLOAD_ALLOCATION_REMOTE };
struct drm_dp_mst_atomic_payload { struct drm_dp_mst_port *port; s8 vc_start_slot; u8 vcpi; int time_slots; int pbn; bool delete:1; bool dsc_enabled:1; int payload_allocation_status; struct list_head next; };
struct drm_dp_mst_topology_state { struct list_head payloads; u8 start_slot; struct { uint32_t full; } pbn_div; };
#define dfixed_trunc(A) ((A).full >> 12)
struct drm_dp_mst_topology_mgr { struct { struct drm_dp_mst_topology_state *state; } base; void *dev; bool mst_state; u8 payload_count, next_start_slot; };
#define to_drm_dp_mst_topology_state(x) (x)
#define drm_dbg_kms(...) do{}while(0)
#define STATIC_IFN_KUNIT static
static struct drm_dp_mst_port *drm_dp_mst_topology_get_port_validated(struct drm_dp_mst_topology_mgr *m, struct drm_dp_mst_port *p){ return p->alive ? p : NULL; }
static void drm_dp_mst_topology_put_port(struct drm_dp_mst_port *p){}
static void drm_dp_mst_put_port_malloc(struct drm_dp_mst_port *p){}
static int drm_dp_create_payload_at_dfp(struct drm_dp_mst_topology_mgr *m, struct drm_dp_mst_atomic_payload *p){ return 0; }
static void drm_dp_remove_payload_part1(struct drm_dp_mst_topology_mgr *m, struct drm_dp_mst_topology_state *s, struct drm_dp_mst_atomic_payload *p){}
static int drm_dp_add_payload_part2(struct drm_dp_mst_topology_mgr *m, struct drm_dp_mst_atomic_payload *p){ return 0; }
static struct drm_dp_mst_atomic_payload *drm_atomic_get_mst_payload_state(struct drm_dp_mst_topology_state *s, struct drm_dp_mst_port *port){ struct drm_dp_mst_atomic_payload *p; list_for_each_entry(p,&s->payloads,next) if(p->port==port) return p; return NULL; }
#include "k_drm.inc"

enum mst_progress_status { MST_ALLOCATE_NEW_PAYLOAD=1, MST_CLEAR_ALLOCATED_PAYLOAD=2 };
struct amdgpu_dm_connector { struct amdgpu_dm_connector *mst_root; struct drm_dp_mst_topology_mgr mst_mgr; struct drm_dp_mst_port *mst_output_port; int mst_status; };
struct dc_context { void *logger; };
enum { DP_UNKNOWN_ENCODING, DP_8b_10b_ENCODING };
struct dc_link_settings { int link_rate; };
struct dc_dp_mst_stream_allocation_table { int stream_count; };
enum { dc_connection_none, dc_connection_mst_branch };
struct dc_link { int type; struct dc_context *ctx; struct dc_link_settings cur_link_settings; struct dc_dp_mst_stream_allocation_table mst_stream_alloc_table; int link_index; };
struct dc_stream_state { void *dm_stream_context; struct dc_link *link; struct dc_context *ctx; };
static void amdgpu_dm_set_mst_status(int *s, int f, bool set){}
static void fill_dc_mst_payload_table_from_drm(struct dc_link *l, bool en, struct drm_dp_mst_atomic_payload *t, struct dc_dp_mst_stream_allocation_table *tbl){ tbl->stream_count=1; }
#include "k_helpers.inc"

enum dc_status { DC_OK=1, DC_ERROR_UNEXPECTED=-1, DC_UNSUPPORTED_VALUE=-2 };
enum act_return_status { ACT_SUCCESS, ACT_LINK_LOST, ACT_FAILED };
struct fixed31_32 { long long value; };
static struct fixed31_32 dc_fixpt_from_int(int v){ return (struct fixed31_32){ (long long)v<<32 }; }
static struct fixed31_32 dc_fixpt_div(struct fixed31_32 a, struct fixed31_32 b){ return (struct fixed31_32){ (a.value<<16)/(b.value>>16) }; }
struct link_resource { int x; };
struct pipe_ctx { struct dc_stream_state *stream; struct { void *stream_enc, *hpo_dp_stream_enc; } stream_res; struct link_resource link_res; int pipe_idx; };
struct link_hwss { struct { void (*set_throttled_vcp_size)(struct pipe_ctx*, struct fixed31_32); void (*set_hblank_min_symbol_width)(struct pipe_ctx*, const struct dc_link_settings*, struct fixed31_32); void (*update_stream_allocation_table)(struct dc_link*, const struct link_resource*, const struct dc_dp_mst_stream_allocation_table*); } ext; };
static void upd_tbl(struct dc_link*l,const struct link_resource*r,const struct dc_dp_mst_stream_allocation_table*t){}
static const struct link_hwss hw = { .ext = { .update_stream_allocation_table = upd_tbl } };
static const struct link_hwss *get_link_hwss(struct dc_link *l, struct link_resource *r){ return &hw; }
#define DC_LOGGER_INIT(x)
static int verbose;
#define DC_LOG_WARNING(...) do{}while(0)
#define DC_LOG_DEBUG(...) do{ if(verbose) printf("      kernel(debug): " __VA_ARGS__); }while(0)
#define DC_LOG_ERROR(...) do{ if(verbose) printf("      kernel(error): " __VA_ARGS__); }while(0)
#define ASSERT(x)
static int link_dp_get_encoding_format(const struct dc_link_settings *s){ return s->link_rate ? DP_8b_10b_ENCODING : DP_UNKNOWN_ENCODING; }
static void update_mst_stream_alloc_table(struct dc_link*l,void*a,void*b,const struct dc_dp_mst_stream_allocation_table*t){}
static void remove_stream_from_alloc_table(struct dc_link*l,void*a,void*b){}
static void print_mst_streams(struct dc_link*l){}
static enum act_return_status dm_helpers_dp_mst_poll_for_allocation_change_trigger(struct dc_context*c,const struct dc_stream_state*s){ return ACT_SUCCESS; }
static struct fixed31_32 get_pbn_per_slot(struct dc_stream_state *s){ return dc_fixpt_from_int(29); }
static struct fixed31_32 get_pbn_from_timing(struct pipe_ctx *p){ return dc_fixpt_from_int(600); }
static void log_vcp_x_y(const struct dc_link*l, struct fixed31_32 x){}
#ifdef FIXED
#include "k_dpms_fixed.inc"
#else
#include "k_dpms_orig.inc"
#endif

/* ---------------- test driver ---------------- */
static struct dc_context ctx; static struct dc_link link; static struct amdgpu_dm_connector root;
static struct drm_dp_mst_topology_state mst; static int bad;
static struct S { struct drm_dp_mst_port port; struct amdgpu_dm_connector conn; struct dc_stream_state stream; struct pipe_ctx pipe; struct drm_dp_mst_atomic_payload pl; int on; } s[3];
static void init(void){ memset(&root,0,sizeof root); memset(&link,0,sizeof link); memset(s,0,sizeof s); bad=0;
  mst.payloads.next=mst.payloads.prev=&mst.payloads; mst.start_slot=1; mst.pbn_div.full=29<<12;
  root.mst_mgr.base.state=&mst; root.mst_root=NULL; link.ctx=&ctx; }
static void plug(int training_ok){ link.type=dc_connection_mst_branch; link.cur_link_settings.link_rate = training_ok ? 0x1e : 0; root.mst_mgr.mst_state=true; for(int i=0;i<3;i++) s[i].port.alive=1; }
static void unplug_mst_off(void){ link.type=dc_connection_none; root.mst_mgr.mst_state=false; for(int i=0;i<3;i++) s[i].port.alive=0; }
static void enable(int i,int slots){ struct S *x=&s[i]; x->conn.mst_root=&root; x->conn.mst_output_port=&x->port; x->stream.dm_stream_context=&x->conn; x->stream.link=&link; x->stream.ctx=&ctx; x->pipe.stream=&x->stream;
  memset(&x->pl,0,sizeof x->pl); x->pl.port=&x->port; x->pl.vcpi=i+1; x->pl.time_slots=slots; x->pl.pbn=slots*29; x->pl.vc_start_slot=-1; list_add_tail(&x->pl.next,&mst.payloads); x->on=1;
  allocate_mst_payload(&x->pipe); }
static void disable(int i){ struct S *x=&s[i]; if(!x->on) return; x->pl.delete=true; deallocate_mst_payload(&x->pipe); list_del(&x->pl.next); x->on=0; }
static void show(const char *w){ printf("  %-44s payload_count=%3u next_start_slot=%3u |", w, root.mst_mgr.payload_count, root.mst_mgr.next_start_slot);
  for(int i=0;i<3;i++) if(s[i].on && s[i].pl.vc_start_slot>=0){ int e=s[i].pl.vc_start_slot+s[i].pl.time_slots-1; printf(" %02d-%02d%s", s[i].pl.vc_start_slot,e,e>63?"!":""); if(e>63) bad=1; } printf("\n"); }
static void idle(void){ if(root.mst_mgr.payload_count){ bad=1; printf("  ** payload_count != 0 with no streams\n"); } }
static void bringup(void){ enable(0,38); show("hotplug: first stream, 1440p75 no DSC"); disable(0); enable(0,21); enable(1,22); enable(2,20); show("hotplug: three streams with DSC"); }
static int verdict(void){ printf("  -> %s\n\n", bad?"BROKEN":"ok"); return bad; }
int main(void){ int f=0;
#ifdef FIXED
  printf("===== PATCHED link_dpms.c =====\n");
#else
  printf("===== STOCK v7.3.6 =====\n");
#endif
  printf("A. healthy plug / unplug / replug\n"); init(); plug(1); bringup(); disable(0); disable(1); disable(2); unplug_mst_off(); show("after unplug"); idle(); plug(1); bringup(); f|=verdict();
  printf("B. link training fails at first enable, then replug (the 07:38 boot)\n"); init(); verbose=1; plug(0); enable(0,31); show("enable with failed training"); unplug_mst_off(); disable(0); verbose=0; show("failed stream torn down"); idle(); plug(1); bringup(); f|=verdict();
  printf("C. cable pulled: MST off first, streams torn down after\n"); init(); plug(1); bringup(); unplug_mst_off(); disable(0); disable(1); disable(2); show("after unplug"); idle(); plug(1); bringup(); f|=verdict();
  printf("D. training fails twice in a row, then replug\n"); init(); plug(0); enable(0,31); unplug_mst_off(); disable(0); plug(0); enable(0,31); unplug_mst_off(); disable(0); show("after two failed bring-ups"); idle(); plug(1); bringup(); f|=verdict();
  return f; }
