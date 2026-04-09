<template>
  <div class="team-container">
    <div class="team-card">
      <div class="card-header">
        <div class="title-area">
          <h3 class="team-name">{{ team.name }}</h3>
          <span :class="['status-badge', team.isOpen ? 'open' : 'closed']">
            {{ team.isOpen ? 'Public' : 'Private' }}
          </span>
        </div>
        <div class="thread-count">
          <span class="count-num">{{ team.channels.length }}</span>
          <span class="count-label">channels</span>
        </div>
      </div>
      
      <div class="team-footer">
        <div class="user-stack">
          <div class="avatar-group">
            <div 
              v-for="n in Math.min(team.userCount, 3)" 
              :key="n" 
              class="avatar-circle"
              :style="{ backgroundColor: avatarColors[n-1] }"
            ></div>
            <div v-if="team.userCount > 3" class="avatar-more">+{{ team.userCount - 3 }}</div>
          </div>
          <span class="member-text">{{ team.userCount }} members active</span>
        </div>
      </div>
    </div>

    <div class="threads-wrapper">
      <div class="connector-line"></div>
      <div class="channel-list">
        <div 
          v-for="channel in team.channels" 
          :key="channel.id" 
          class="channel-node"
          @click="goToChannel(channel)"
        >
          <div class="channel-content">
            <div class="channel-icon-box">#</div>
            <div class="channel-details">
              <p class="t-name">{{ channel.name }}</p>
              <p class="t-id">Ref: {{ channel.id }}</p>
            </div>
            <div class="channel-action">→</div>
          </div>
        </div>
      </div>
    </div>
  </div>
</template>

<script setup>
import { useRouter } from 'vue-router';

const router = useRouter();

defineProps({
  team: { type: Object, required: true }
});

const avatarColors = ['#7AAACE', '#9CD5FF', '#355872'];

const goToChannel = (channel) => {
  router.push({
    name: 'channel',
    params: { id: channel.id },
    query: { name: channel.name }
  });
};
</script>

<style scoped>
/* Main Container */
.team-container {
  margin-bottom: 24px;
}

/* Team Card Styling */
.team-card {
  background: #ffffff;
  border-radius: 12px;
  border: 1px solid rgba(122, 170, 206, 0.3);
  padding: 20px;
  box-shadow: 0 4px 12px rgba(53, 88, 114, 0.04);
  position: relative;
  z-index: 2;
  transition: border-color 0.3s ease;
}

.team-card:hover {
  border-color: #7AAACE;
}

.card-header {
  display: flex;
  justify-content: space-between;
  align-items: flex-start;
  margin-bottom: 20px;
}

.team-name {
  color: #355872;
  font-size: 1.15rem;
  font-weight: 700;
  margin: 0 0 6px 0;
}

.status-badge {
  font-size: 10px;
  font-weight: 700;
  text-transform: uppercase;
  padding: 2px 8px;
  border-radius: 4px;
}

.status-badge.open { background: #eefdf3; color: #27ae60; }
.status-badge.closed { background: #fff5f5; color: #e74c3c; }

.thread-count {
  text-align: right;
  display: flex;
  flex-direction: column;
}

.count-num { font-size: 1.2rem; font-weight: 800; color: #355872; line-height: 1; }
.count-label { font-size: 10px; color: #7AAACE; text-transform: uppercase; letter-spacing: 0.5px; }

/* Avatars */
.avatar-group { display: flex; align-items: center; margin-right: 12px; }
.avatar-circle {
  width: 24px;
  height: 24px;
  border-radius: 50%;
  border: 2px solid #fff;
  margin-left: -8px;
}
.avatar-circle:first-child { margin-left: 0; }
.avatar-more {
  width: 24px;
  height: 24px;
  border-radius: 50%;
  background: #F7F8F0;
  color: #7AAACE;
  font-size: 9px;
  font-weight: 700;
  display: flex;
  align-items: center;
  justify-content: center;
  border: 2px solid #fff;
  margin-left: -8px;
}

.member-text { font-size: 12px; color: #6b7c93; font-weight: 500; }

/* Channels Navigation */
.threads-wrapper {
  margin-left: 24px;
  position: relative;
  margin-top: -8px;
  padding-bottom: 8px;
}

.connector-line {
  position: absolute;
  left: 0;
  top: 0;
  bottom: 20px;
  width: 2px;
  background: #9CD5FF;
  opacity: 0.3;
}

.channel-node {
  padding-left: 20px;
  margin-top: 12px;
  cursor: pointer;
}

.channel-content {
  background: rgba(255, 255, 255, 0.5);
  border: 1px solid rgba(122, 170, 206, 0.15);
  border-radius: 8px;
  padding: 10px 14px;
  display: flex;
  align-items: center;
  transition: all 0.2s ease;
}

.channel-content:hover {
  background: #ffffff;
  transform: translateX(4px);
  border-color: #7AAACE;
  box-shadow: 0 4px 8px rgba(53, 88, 114, 0.05);
}

.channel-icon-box { color: #7AAACE; font-weight: bold; margin-right: 12px; }
.t-name { font-size: 13px; font-weight: 600; color: #355872; margin: 0; }
.t-id { font-size: 10px; color: #7AAACE; margin: 0; }
.channel-action { margin-left: auto; color: #9CD5FF; font-weight: bold; }
.channel-node:hover .channel-action { color: #355872; }
</style>