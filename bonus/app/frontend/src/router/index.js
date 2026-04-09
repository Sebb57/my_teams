import { createRouter, createWebHistory } from 'vue-router';
import LoginView from '../views/Login.vue';

const routes = [
  { path: '/', name: 'login', component: LoginView },
  {
    path: '/dashboard',
    component: () => import('../views/DashBoard.vue'),
    children: [
      { path: 'teams', name: 'teams-overview', component: () => import('../views/TeamsView.vue') },
      { path: 'chat', name: 'direct-messages', component: () => import('../views/DirectMessagesView.vue') },
      { path: 'channel/:id', name: 'channel', component: () => import('../views/ChannelView.vue') },
      { path: '', redirect: { name: 'teams-overview' } }
    ]
  }
];

const router = createRouter({
  history: createWebHistory(),
  routes
});

export default router;