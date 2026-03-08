/* SPDX-License-Identifier: (GPL-2.0-only OR BSD-3-Clause) */
/*
 * Copyright (c) 2020 MediaTek Inc.
 */

#undef TRACE_SYSTEM
#define TRACE_SYSTEM tee

#if !defined(_TRACE_TEE_H) || defined(TRACE_HEADER_MULTI_READ)
#define _TRACE_TEE_H
#include <linux/tracepoint.h>
#include <linux/time.h>
#include <linux/trace_events.h>

#define MTK_TRACE_TEE_START(buf, param, start) \
	do { \
		start = ktime_get(); \
		trace_tee_start(buf, param, ktime_to_ms(start)); \
	} while (0)

#define MTK_TRACE_TEE_END(buf, param, ret, start, end) \
	do { \
		s64 diff_ms; \
		end = ktime_get(); \
		diff_ms = ktime_to_ms(ktime_sub(end, start)); \
		trace_tee_end(buf, param, ret, ktime_to_ms(start), \
				ktime_to_ms(end), diff_ms); \
	} while (0)

/*
 * Tracepoint for calling tee_end:
 */
TRACE_EVENT(tee_end,

	TP_PROTO(char	*prefix,
		uint32_t param,
		uint32_t ret,
		s64	t1,
		s64	t2,
		s64 	diff),

	TP_ARGS(prefix, param, ret, t1, t2, diff),

	TP_STRUCT__entry(
		__array(	char,	prefix,		36	)
		__field(	s64,			t1	)
		__field(	s64,			t2	)
		__field(	s64,			cost	)
		__field(	uint32_t,		param	)
		__field(	uint32_t,		ret	)
	),

	TP_fast_assign(
		strcpy(__entry->prefix, prefix);
		__entry->t1	= t1;
		__entry->t2	= t2;
		__entry->cost	= diff;
		__entry->param	= param;
		__entry->ret	= ret;
	),

	TP_printk("%s param:%x ret:%x start:%lld end:%lld cost:%lld", __entry->prefix,
		__entry->param, __entry->ret,
		__entry->t1, __entry->t2, __entry->cost)
);

TRACE_EVENT(tee_start,

	TP_PROTO(char *prefix,
		uint32_t param,
		s64	t1),

	TP_ARGS(prefix, param, t1),

	TP_STRUCT__entry(
		__array(	char,	prefix,		36	)
		__field(	s64,			t1	)
		__field(	uint32_t,		param	)
	),

	TP_fast_assign(
		strcpy(__entry->prefix, prefix);
		__entry->t1	= t1;
		__entry->param	= param;
	),

	TP_printk("%s param:%x start:%lld", __entry->prefix,
		__entry->param, __entry->t1)
);
#endif
/* This part must be outside protection */
#include <trace/define_trace.h>
