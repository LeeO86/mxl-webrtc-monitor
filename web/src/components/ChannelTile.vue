<script setup>
// One channel in the multiview: its player (WHEP, HLS fallback), state, source, audio meters with
// the monitored pair, mute, and the stream's viewers. A click on the picture shows it full size.
// TSL tally: the left lamp shows LH, the right lamp RH, the picture's border the text tally, else RH,
// else LH; with tally_text the label sits on the text tally colour.
// As a widget (/widget/channel) it fills its frame: title (labels), picture and meters, nothing else.
import { computed, onMounted, onUnmounted, ref, watch } from "vue";
import Meters from "./Meters.vue";
import Pill from "./Pill.vue";
import { STATE_TEXT, TALLY, pairChannels, reasonText, stateKind, tallyClass } from "../api.js";
import { createPlayer, playbackKey } from "../player.js";
import { tslEnabled } from "../store.js";

const props = defineProps({
  channel: { type: Object, required: true },
  expanded: { type: Boolean, default: false },
  widget: { type: Boolean, default: false },
  labels: { type: Boolean, default: true },
  meters: { type: Boolean, default: true },
});
defineEmits(["toggle"]);

const video = ref(null);
const mode = ref("connecting");
const muted = ref(true);
let player = null;

const key = computed(() => playbackKey(props.channel));
function start() {
  if (!player) return;
  video.value.muted = muted.value;
  player.play(props.channel);
}
watch(key, start);
onMounted(() => {
  player = createPlayer(video.value, (m) => (mode.value = m));
  start();
});
onUnmounted(() => player?.stop());

function toggleMute() {
  muted.value = !muted.value;
  video.value.muted = muted.value;
  if (!muted.value) video.value.play().catch(() => {});
}

const MODES = {
  connecting: { text: "connecting", kind: "neutral" },
  webrtc: { text: "WebRTC", kind: "ok" },
  hls: { text: "HLS", kind: "warn" },
  blocked: { text: "blocked", kind: "bad" },
  failed: { text: "failed", kind: "bad" },
};
const c = computed(() => props.channel);
const source = computed(() => {
  const ch = c.value;
  if (ch.video.state === "not_routed") return "video not routed";
  if (ch.video.state === "waiting") return `waiting: ${reasonText(ch.video.reason) || "no flow yet"}`;
  if (ch.video.state === "unsupported") return `unsupported: ${reasonText(ch.video.reason)}`;
  return [ch.source_label, ch.format].filter(Boolean).join(" · ") || "–";
});
const audioText = computed(() => {
  const a = c.value.audio;
  if (a.state === "not_routed") return "audio not routed";
  const pair = pairChannels(c.value.audio_pair);
  return `audio ${STATE_TEXT[a.state]} · ${c.value.audio_channels} ch · pair ${pair.join("/")}${c.value.downmix === "mono" ? " mono" : ""}`;
});
const tallyTitle = computed(() => {
  const ch = c.value;
  return `TSL: left ${TALLY[ch.tsl_lh]}, text ${TALLY[ch.tsl_text_tally]}, right ${TALLY[ch.tsl_rh]}${ch.tsl_text ? ` · ${ch.tsl_text}` : ""}`;
});
</script>

<template>
  <div class="panel tile" :class="{ widget, expanded }">
    <h3 v-if="labels">
      <span v-if="tslEnabled" class="lamp" :class="tallyClass(c.tsl_lh)" :title="tallyTitle"></span>
      <span class="idx">{{ c.index }}</span>
      <span class="name" :class="c.tally_text && tallyClass(c.tsl_text_tally)" :title="`Channel ${c.index}: ${c.video_label} / ${c.audio_label}`">{{ c.video_label }}</span>
      <span class="spacer"></span>
      <span class="state-tag" :class="c.video.state">{{ STATE_TEXT[c.video.state] || c.video.state }}</span>
      <span v-if="tslEnabled" class="lamp" :class="tallyClass(c.tsl_rh)" :title="tallyTitle"></span>
    </h3>
    <div class="picture" :class="tallyClass(c.tally)" :title="widget ? undefined : expanded ? 'Back to the grid' : 'Full size'" @click="widget || $emit('toggle')">
      <video ref="video" autoplay playsinline muted></video>
      <span v-if="mode === 'blocked'" class="ov bl hint">Playback blocked on https: set PREVIEW_WHEP_URL and PREVIEW_HLS_URL.</span>
    </div>
    <template v-if="!widget">
      <div class="srcline" :title="source">{{ source }}</div>
      <div class="statusline">
        <button class="btn small" :class="{ secondary: muted }" :aria-pressed="!muted" :title="muted ? 'Listen to this channel' : 'Mute'" @click="toggleMute">
          {{ muted ? "Unmute" : "Mute" }}
        </button>
        <Meters :peaks="c.meters.peak_dbfs" :rms="c.meters.rms_dbfs" :selected="pairChannels(c.audio_pair)" :label="`${c.audio_label} levels`" />
      </div>
      <div class="statusline">
        <span :class="{ warn: stateKind(c.audio.state) === 'warn' }">{{ audioText }}</span>
        <span>{{ c.encoder || "–" }} · {{ c.preview_height }}p</span>
        <span :title="`${c.viewers.webrtc} WebRTC, ${c.viewers.hls} HLS`">viewers {{ c.viewers.webrtc + c.viewers.hls }}</span>
        <span v-if="c.label_duplicate" class="warn">label used twice</span>
        <span class="spacer"></span>
        <Pill :text="MODES[mode].text" :kind="MODES[mode].kind" title="what this page plays" />
      </div>
    </template>
    <Meters v-else-if="meters" :peaks="c.meters.peak_dbfs" :rms="c.meters.rms_dbfs" :selected="pairChannels(c.audio_pair)" :label="`${c.audio_label} levels`" />
  </div>
</template>
