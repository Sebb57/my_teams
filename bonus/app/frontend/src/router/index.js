import { createRouter, createWebHistory } from 'vue-router';
import LoginView from '../views/Login.vue';
import { useSocketStore } from '../stores/socket';

const routes = [
  { path: '/', redirect: '/login' },
  { path: '/login', name: 'login', component: LoginView },
  {
    path: '/dashboard',
    component: () => import('../views/DashBoard.vue'),
    children: [
      { 
        path: 'teams', 
        name: 'teams-overview', 
        component: () => import('../views/TeamsView.vue')
      },
      { 
        path: 'chat', 
        name: 'direct-messages', 
        component: () => import('../views/DirectMesasge/DirectMessagesView.vue') 
      },
      { 
        path: 'channel/:id', 
        name: 'channel', 
        component: () => import('../views/ChannelView.vue') 
      },
      { 
        path: 'thread/:threadUuid', 
        name: 'thread-view', 
        component: () => import('../views/ThreadView.vue') 
      },
      { path: '', redirect: { name: 'teams-overview' } }
    ]
  },
  { 
    path: '/teams/:teamUuid', 
    name: 'team-details', 
    component: () => import('../views/TeamView.vue') 
  },
];

const router = createRouter({
  history: createWebHistory(),
  routes
});

// Global router guard to sync context with backend based on route
router.afterEach(async (to) => {
  const socketStore = useSocketStore();
  
  if (to.name === 'login') return;
  
  // Skip if not connected
  if (!socketStore.isConnected) return;

  let team = null;
  let channel = null;
  let thread = null;

  // Determine context based on route
  if (to.name === 'teams-overview') {
    // Dashboard/Teams view - reset to global context
    team = null;
    channel = null;
    thread = null;
  } else if (to.name === 'team-details') {
    // Team detail view
    team = to.params.teamUuid;
  } else if (to.name === 'channel') {
    // Channel view - need team and channel
    team = socketStore.context.team_uuid;
    channel = to.params.id;
  } else if (to.name === 'thread-view') {
    // Thread view - need team, channel, and thread
    team = socketStore.context.team_uuid;
    channel = socketStore.context.channel_uuid;
    thread = to.params.threadUuid;
  } else if (to.name === 'direct-messages') {
    // Direct messages - reset to global context
    team = null;
    channel = null;
    thread = null;
  }

  // Sync context only if it changed
  const contextChanged = 
    team !== socketStore.context.team_uuid ||
    channel !== socketStore.context.channel_uuid ||
    thread !== socketStore.context.thread_uuid;

  if (contextChanged) {
    await socketStore.setContext(team, channel, thread);
  }
});

export default router;