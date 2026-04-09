<template>
  <div class="channel-view">
    <header class="channel-header">
      <div class="header-left">
        <button @click="$router.back()" class="back-btn">← Back</button>
        <span class="hash">#</span>
        <h1>{{ $route.query.name || 'Channel' }}</h1>
      </div>
      <div class="header-right">
        <span class="info-pill">ID: {{ $route.params.id }}</span>
      </div>
    </header>

    <div class="posts-container">
      <div class="compose-card">
        <textarea placeholder="Start a new discussion..."></textarea>
        <div class="compose-actions">
          <button class="post-btn">Post to Channel</button>
        </div>
      </div>

      <div v-for="post in mockPosts" :key="post.id" class="post-card">
        <div class="post-sidebar">
          <div class="post-avatar">{{ post.author[0] }}</div>
        </div>
        <div class="post-main">
          <div class="post-meta">
            <span class="author-name">{{ post.author }}</span>
            <span class="post-time">{{ post.time }}</span>
          </div>
          <p class="post-content">{{ post.content }}</p>
          <div class="post-footer">
            <span class="reply-count">{{ post.replies }} replies</span>
          </div>
        </div>
      </div>
    </div>
  </div>
</template>

<script setup>
const mockPosts = [
  { id: 1, author: 'Alex Rivers', time: '2h ago', content: 'Has anyone seen the updated documentation for the new API endpoints?', replies: 3 },
  { id: 2, author: 'Sam Chen', time: '5h ago', content: 'Deployment to production was successful. Great job everyone!', replies: 12 },
  { id: 3, author: 'Jordan Blake', time: 'Yesterday', content: 'Friendly reminder that we have a sync meeting tomorrow at 10 AM.', replies: 0 }
];
</script>

<style scoped>
.channel-view {
  background: var(--off-white);
  min-height: 100vh;
  padding: 30px;
}

.channel-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
  border-bottom: 2px solid rgba(122, 170, 206, 0.2);
  padding-bottom: 20px;
  margin-bottom: 30px;
}

.header-left { display: flex; align-items: center; gap: 15px; }
.back-btn { background: none; border: 1px solid var(--mid-blue); color: var(--deep-blue); padding: 5px 12px; border-radius: 6px; cursor: pointer; }
.hash { font-size: 24px; color: var(--mid-blue); font-weight: 800; }
h1 { color: var(--deep-blue); margin: 0; font-size: 24px; }

.info-pill { background: white; padding: 4px 12px; border-radius: 20px; font-size: 12px; color: var(--mid-blue); border: 1px solid rgba(122, 170, 206, 0.2); }

.posts-container { max-width: 800px; margin: 0 auto; display: flex; flex-direction: column; gap: 20px; }

.compose-card { background: white; padding: 20px; border-radius: 12px; box-shadow: 0 2px 10px rgba(0,0,0,0.03); }
textarea { width: 100%; border: 1px solid #edf1f5; border-radius: 8px; padding: 12px; resize: none; min-height: 80px; font-family: inherit; }
.compose-actions { display: flex; justify-content: flex-end; margin-top: 10px; }
.post-btn { background: var(--deep-blue); color: white; border: none; padding: 8px 20px; border-radius: 6px; cursor: pointer; font-weight: 600; }

.post-card { background: white; border-radius: 12px; padding: 20px; display: flex; gap: 15px; border: 1px solid rgba(122, 170, 206, 0.1); }
.post-avatar { width: 40px; height: 40px; background: var(--sky-blue); color: var(--deep-blue); border-radius: 8px; display: flex; align-items: center; justify-content: center; font-weight: bold; }
.post-main { flex: 1; }
.post-meta { display: flex; gap: 10px; align-items: center; margin-bottom: 8px; }
.author-name { font-weight: 700; color: var(--deep-blue); }
.post-time { font-size: 12px; color: var(--text-muted); }
.post-content { color: var(--text-main); line-height: 1.5; margin: 0 0 12px 0; }
.post-footer { font-size: 12px; color: var(--mid-blue); font-weight: 600; cursor: pointer; }
</style>